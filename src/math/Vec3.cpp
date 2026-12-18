/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Vec3.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaparic <alaparic@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 01:15:56 by alaparic          #+#    #+#             */
/*   Updated: 2026/12/16 13:19:56 by alaparic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cmath>
#include "../../include/Vec3.hpp"

Vec3::Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

Vec3::Vec3(const Vec3 &copy)
{
	*this = copy;
}

Vec3 &Vec3::operator=(const Vec3 &assign)
{
	if (this != &assign)
	{
		x = assign.x;
		y = assign.y;
		z = assign.z;
	}
	return *this;
}

Vec3::~Vec3() {}

Vec3 Vec3::operator+(const Vec3 &other) const
{
	return Vec3(x + other.x, y + other.y, z + other.z);
}

Vec3 Vec3::operator-(const Vec3 &other) const
{
	return Vec3(x - other.x, y - other.y, z - other.z);
}

Vec3 Vec3::operator*(const float other) const
{
	return Vec3(x * other, y * other, z * other);
}

float Vec3::dot(const Vec3 &other) const
{
	return x * other.x + y * other.y + z * other.z;
}

Vec3 Vec3::cross(const Vec3 &other) const
{
	return Vec3(y * other.z - z * other.y,
				z * other.x - x * other.z,
				x * other.y - y * other.x);
}

Vec3 Vec3::normalize() const
{
	float len = this->length();
	if (len == 0)
		return Vec3(0, 0, 0);
	return Vec3(x / len, y / len, z / len);
}

float Vec3::length() const
{
	return std::sqrt(x * x + y * y + z * z);
}
