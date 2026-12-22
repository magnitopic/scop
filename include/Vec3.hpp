/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Vec3.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaparic <alaparic@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 01:14:54 by alaparic          #+#    #+#             */
/*   Updated: 2026/12/22 01:18:51 by alaparic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VEC3_HPP_
#define VEC3_HPP_

#include <iostream>

class Vec3
{
public:
	float x, y, z;

	Vec3(float x = 0, float y = 0, float z = 0);
	Vec3(const Vec3 &copy);
	Vec3 &operator=(const Vec3 &assign);
	~Vec3();

	Vec3 operator+(const Vec3 &other) const;
	Vec3 operator-(const Vec3 &other) const;
	Vec3 operator*(const float other) const;
	float dot(const Vec3 &other) const;
	Vec3 cross(const Vec3 &other) const;
	Vec3 normalize() const;
	float length() const;
};

#endif
