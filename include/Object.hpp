/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Object.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaparic <alaparic@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/05 13:06:18 by alaparic          #+#    #+#             */
/*   Updated: 2026/12/22 10:08:07 by alaparic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef OBJECT_HPP_
#define OBJECT_HPP_

#include <vector>
#include <map>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include "Vec3.hpp"

class Object
{
private:
	size_t lineNumber;
	std::map<std::string, Vec3> materials; // name -> Kd color from the .mtl
	Vec3 currentColor;					   // color of the last "usemtl"
	bool hasColor;

	std::ifstream openFile(std::string const &filename);
	std::runtime_error parseError(const std::string &msg) const;

	float parseFloat(const std::string &token) const;
	void parseFloats(std::istringstream &iss, std::vector<float> &out,
					 size_t minCount, size_t maxCount, const std::string &tag);
	int resolveIndex(const std::string &token, size_t count, const std::string &kind) const;
	void parseFaceLine(std::istringstream &iss);
	void loadMaterials(const std::string &path);

public:
	// Raw data, flat arrays as read from the file
	std::vector<float> vertices;  // x y z
	std::vector<float> texCoords; // u v
	std::vector<float> normals;	  // x y z

	// Triangulated faces, one entry per triangle corner.
	std::vector<unsigned int> faces;
	std::vector<int> faceTexIndices;
	std::vector<int> faceNormIndices;
	// One entry per triangle: r g b, then 1 if it came from a material (else 0)
	std::vector<float> faceColors;

	Object();
	Object(const Object &copy);
	Object &operator=(const Object &assign);
	~Object();

	Vec3 center;
	float size;

	void parser(std::string const &filename);
	void computeBounds();
};

#endif
