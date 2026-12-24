/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Mesh.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaparic <alaparic@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 12:29:56 by alaparic          #+#    #+#             */
/*   Updated: 2026/12/22 01:31:22 by alaparic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MESH_HPP_
#define MESH_HPP_

#include <vector>
#include "Object.hpp"
#include "Vec3.hpp"

class Mesh
{
private:
	unsigned int _vao;
	unsigned int _vbo;
	int _count;

	static std::vector<float> buildVertices(const Object &obj);

public:
	explicit Mesh(const Object &obj);
	Mesh(const Mesh &) = delete;
	Mesh &operator=(const Mesh &) = delete;
	~Mesh();

	void draw() const;
};

#endif
