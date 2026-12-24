/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Mesh.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaparic <alaparic@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 12:34:27 by alaparic          #+#    #+#             */
/*   Updated: 2026/12/24 12:43:33 by alaparic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/Mesh.hpp"
#include <glad/glad.h>
#include <cmath>

// position (x y z) + texture coordinate (u v) + face color (r g b, from material)
static const int FLOATS_PER_VERTEX = 9;
// Models up to this many triangles are treated as flat-faced
static const size_t FLAT_MODEL_TRIANGLES = 500;

static Vec3 position(const Object &obj, unsigned int index)
{
	return Vec3(obj.vertices[index * 3], obj.vertices[index * 3 + 1], obj.vertices[index * 3 + 2]);
}

// The axis (+-X, +-Y or +-Z) closest to the direction n
static Vec3 closestAxis(const Vec3 &n)
{
	float x = std::fabs(n.x);
	float y = std::fabs(n.y);
	float z = std::fabs(n.z);

	if (x >= y && x >= z)
		return Vec3(n.x < 0 ? -1.0f : 1.0f, 0.0f, 0.0f);
	if (y >= z)
		return Vec3(0.0f, n.y < 0 ? -1.0f : 1.0f, 0.0f);
	return Vec3(0.0f, 0.0f, n.z < 0 ? -1.0f : 1.0f);
}

static void planeAxes(const Vec3 &n, Vec3 &right, Vec3 &up)
{
	right = Vec3(0.0f, 1.0f, 0.0f).cross(n);
	// n is vertical (or the triangle has no area): any horizontal axis works
	if (right.length() < 0.0001f)
		right = Vec3(1.0f, 0.0f, 0.0f);
	right = right.normalize();
	up = n.cross(right).normalize();
}

std::vector<float> Mesh::buildVertices(const Object &obj)
{
	std::vector<float> out;
	out.reserve(obj.faces.size() * FLOATS_PER_VERTEX);
	bool flatModel = obj.faces.size() / 3 <= FLAT_MODEL_TRIANGLES;

	for (size_t i = 0; i + 2 < obj.faces.size(); i += 3)
	{
		Vec3 corners[3];
		for (int c = 0; c < 3; ++c)
			corners[c] = position(obj, obj.faces[i + c]);

		bool hasUv = obj.faceTexIndices[i] >= 0 && obj.faceTexIndices[i + 1] >= 0 && obj.faceTexIndices[i + 2] >= 0;

		// Generated UVs: project the triangle on a plane
		Vec3 normal = (corners[1] - corners[0]).cross(corners[2] - corners[0]).normalize();
		Vec3 right;
		Vec3 up;
		planeAxes(flatModel ? normal : closestAxis(normal), right, up);

		for (int c = 0; c < 3; ++c)
		{
			float u;
			float v;
			if (hasUv)
			{
				int t = obj.faceTexIndices[i + c];
				u = obj.texCoords[t * 2];
				v = obj.texCoords[t * 2 + 1];
			}
			else
			{
				// Same divisor for u and v keeps the image proportions
				Vec3 p = corners[c] - obj.center;
				u = p.dot(right) / obj.size + 0.5f;
				v = p.dot(up) / obj.size + 0.5f;
			}
			const float *color = &obj.faceColors[i / 3 * 4];
			const float vertex[FLOATS_PER_VERTEX] = {corners[c].x, corners[c].y, corners[c].z, u, v,
													 color[0], color[1], color[2], color[3]};
			out.insert(out.end(), vertex, vertex + FLOATS_PER_VERTEX);
		}
	}
	return out;
}

Mesh::Mesh(const Object &obj) : _vao(0), _vbo(0), _count(0)
{
	std::vector<float> data = buildVertices(obj);
	const GLsizei stride = FLOATS_PER_VERTEX * sizeof(float);

	_count = static_cast<int>(data.size() / FLOATS_PER_VERTEX);

	glGenVertexArrays(1, &_vao);
	glGenBuffers(1, &_vbo);
	glBindVertexArray(_vao);
	glBindBuffer(GL_ARRAY_BUFFER, _vbo);
	glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.data(), GL_STATIC_DRAW);

	// location 0: position, location 1: texture coordinate, location 2: color
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void *)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, (void *)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, stride, (void *)(5 * sizeof(float)));
	glEnableVertexAttribArray(2);
	glBindVertexArray(0);
}

Mesh::~Mesh()
{
	glDeleteVertexArrays(1, &_vao);
	glDeleteBuffers(1, &_vbo);
}

void Mesh::draw() const
{
	glBindVertexArray(_vao);
	glDrawArrays(GL_TRIANGLES, 0, _count);
}
