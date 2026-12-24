/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Object.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaparic <alaparic@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/05 13:05:48 by alaparic          #+#    #+#             */
/*   Updated: 2026/12/24 12:41:44 by alaparic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/Object.hpp"
#include <cmath>
#include <algorithm>

// Orthodox methods
Object::Object() : lineNumber(0), hasColor(false), size(1.0f) {}

Object::Object(const Object &copy)
{
	*this = copy;
}

Object &Object::operator=(const Object &assign)
{
	if (this != &assign)
	{
		lineNumber = assign.lineNumber;
		materials = assign.materials;
		currentColor = assign.currentColor;
		hasColor = assign.hasColor;
		faceColors = assign.faceColors;
		vertices = assign.vertices;
		texCoords = assign.texCoords;
		normals = assign.normals;
		faces = assign.faces;
		faceTexIndices = assign.faceTexIndices;
		faceNormIndices = assign.faceNormIndices;
		center = assign.center;
		size = assign.size;
	}
	return *this;
}

Object::~Object() {}

// Parsing file methods
std::ifstream Object::openFile(std::string const &filename)
{
	std::ifstream file(filename);
	if (!file.is_open())
	{
		throw std::runtime_error("Could not open file");
	}
	return file;
}

std::runtime_error Object::parseError(const std::string &msg) const
{
	return std::runtime_error("line " + std::to_string(lineNumber) + ": " + msg);
}

float Object::parseFloat(const std::string &token) const
{
	size_t pos = 0;
	float value;

	try
	{
		value = std::stof(token, &pos);
	}
	catch (const std::exception &)
	{
		throw parseError("invalid number '" + token + "'");
	}
	if (pos != token.size() || !std::isfinite(value))
		throw parseError("invalid number '" + token + "'");
	return value;
}

void Object::parseFloats(std::istringstream &iss, std::vector<float> &out,
						 size_t minCount, size_t maxCount, const std::string &tag)
{
	std::vector<float> values;
	std::string token;

	while (iss >> token)
		values.push_back(parseFloat(token));

	if (values.size() < minCount)
		throw parseError("'" + tag + "' needs at least " + std::to_string(minCount) + " values");

	for (size_t i = 0; i < maxCount; ++i)
		out.push_back(i < values.size() ? values[i] : 0.0f);
}

// Turns an OBJ index (1-based, or negative = relative to the elements read so
// far) into a 0-based index, and checks it points to an existing element.
int Object::resolveIndex(const std::string &token, size_t count, const std::string &kind) const
{
	size_t pos = 0;
	long index;

	try
	{
		index = std::stol(token, &pos);
	}
	catch (const std::exception &)
	{
		throw parseError("invalid " + kind + " index '" + token + "'");
	}
	if (pos != token.size())
		throw parseError("invalid " + kind + " index '" + token + "'");
	if (index == 0)
		throw parseError(kind + " index 0 is not valid (OBJ indices start at 1)");

	long resolved = index > 0 ? index - 1 : static_cast<long>(count) + index;

	if (resolved < 0 || resolved >= static_cast<long>(count))
		throw parseError(kind + " index " + token + " out of range (" + std::to_string(count) + " defined so far)");
	return static_cast<int>(resolved);
}

// Parses "f" corners in any of the forms v, v/vt, v//vn, v/vt/vn
// and triangulates the polygon as a fan.
void Object::parseFaceLine(std::istringstream &iss)
{
	std::vector<unsigned int> posIdx;
	std::vector<int> texIdx;
	std::vector<int> normIdx;
	std::string token;

	while (iss >> token)
	{
		// Split the corner on '/'
		std::vector<std::string> parts;
		size_t start = 0;
		size_t slash;
		while ((slash = token.find('/', start)) != std::string::npos)
		{
			parts.push_back(token.substr(start, slash - start));
			start = slash + 1;
		}
		parts.push_back(token.substr(start));

		if (parts.size() > 3 || parts[0].empty())
			throw parseError("invalid face corner '" + token + "'");

		posIdx.push_back(resolveIndex(parts[0], vertices.size() / 3, "vertex"));
		texIdx.push_back(parts.size() > 1 && !parts[1].empty()
							 ? resolveIndex(parts[1], texCoords.size() / 2, "texture coordinate")
							 : -1);
		normIdx.push_back(parts.size() > 2 && !parts[2].empty()
							  ? resolveIndex(parts[2], normals.size() / 3, "normal")
							  : -1);
	}

	if (posIdx.size() < 3)
		throw parseError("face needs at least 3 vertices");

	// Triangle fan triangulation
	for (size_t i = 1; i + 1 < posIdx.size(); ++i)
	{
		const size_t corners[3] = {0, i, i + 1};
		for (size_t c = 0; c < 3; ++c)
		{
			faces.push_back(posIdx[corners[c]]);
			faceTexIndices.push_back(texIdx[corners[c]]);
			faceNormIndices.push_back(normIdx[corners[c]]);
		}
		faceColors.push_back(currentColor.x);
		faceColors.push_back(currentColor.y);
		faceColors.push_back(currentColor.z);
		faceColors.push_back(hasColor ? 1.0f : 0.0f);
	}
}

namespace
{
	std::string restOfLine(std::istringstream &iss)
	{
		std::string rest;
		std::getline(iss >> std::ws, rest);
		return rest.substr(0, rest.find_last_not_of(" \t\r") + 1);
	}
}

void Object::loadMaterials(const std::string &path)
{
	std::ifstream file(path.c_str());
	if (!file.is_open())
	{
		std::cerr << "Warning: could not open material file " << path << std::endl;
		return;
	}

	std::string line;
	std::string name;
	while (std::getline(file, line))
	{
		std::istringstream iss(line);
		std::string tag;
		if (!(iss >> tag))
			continue;

		if (tag == "newmtl")
			name = restOfLine(iss);
		else if (tag == "Kd" && !name.empty())
		{
			Vec3 color;
			if (iss >> color.x >> color.y >> color.z)
				materials[name] = Vec3(std::max(0.0f, std::min(color.x, 1.0f)),
									   std::max(0.0f, std::min(color.y, 1.0f)),
									   std::max(0.0f, std::min(color.z, 1.0f)));
			else
				std::cerr << "Warning: unreadable color for material " << name << std::endl;
		}
	}
}

void Object::parser(std::string const &filename)
{
	std::ifstream file = this->openFile(filename);
	std::string line;

	lineNumber = 0;
	hasColor = false;
	// .mtl paths are relative to the folder of the .obj
	std::string folder = filename.substr(0, filename.find_last_of('/') + 1);
	while (std::getline(file, line))
	{
		++lineNumber;

		// Handle CRLF line endings
		if (!line.empty() && line[line.size() - 1] == '\r')
			line.erase(line.size() - 1);

		std::istringstream iss(line);
		std::string tag;

		// Blank lines and comments
		if (!(iss >> tag) || tag[0] == '#')
			continue;

		if (tag == "v")
			parseFloats(iss, vertices, 3, 3, tag);
		else if (tag == "vt")
			parseFloats(iss, texCoords, 1, 2, tag);
		else if (tag == "vn")
			parseFloats(iss, normals, 3, 3, tag);
		else if (tag == "f")
			parseFaceLine(iss);
		else if (tag == "mtllib")
			loadMaterials(folder + restOfLine(iss));
		else if (tag == "usemtl")
		{
			std::map<std::string, Vec3>::const_iterator found = materials.find(restOfLine(iss));
			hasColor = found != materials.end();
			currentColor = hasColor ? found->second : Vec3();
		}
		// Other tags are ignored
	}

	if (vertices.empty())
		throw std::runtime_error("Invalid .obj file: No vertices found");

	std::cout << "Parsed " << vertices.size() / 3 << " vertices, "
			  << texCoords.size() / 2 << " texture coordinates, "
			  << normals.size() / 3 << " normals and "
			  << faces.size() / 3 << " triangles." << std::endl;

	file.close();
	computeBounds();
}

void Object::computeBounds()
{
	// start from the first vertex
	Vec3 min(vertices[0], vertices[1], vertices[2]);
	Vec3 max = min;
	for (size_t i = 3; i < vertices.size(); i += 3)
	{
		min.x = std::min(min.x, vertices[i]);
		max.x = std::max(max.x, vertices[i]);
		min.y = std::min(min.y, vertices[i + 1]);
		max.y = std::max(max.y, vertices[i + 1]);
		min.z = std::min(min.z, vertices[i + 2]);
		max.z = std::max(max.z, vertices[i + 2]);
	}
	center = (min + max) * 0.5f;
	Vec3 ext = max - min;
	size = std::max(ext.x, std::max(ext.y, ext.z));
	if (size == 0.0f)
		size = 1.0f;
}
