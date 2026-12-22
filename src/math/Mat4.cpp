/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Mat4.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaparic <alaparic@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 01:15:54 by alaparic          #+#    #+#             */
/*   Updated: 2026/12/22 01:18:26 by alaparic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cmath>
#include "../../include/Mat4.hpp"

Mat4::Mat4()
{
	for (int i = 0; i < 16; ++i)
		m[i] = (i % 5 == 0) ? 1.0f : 0.0f; // 0, 5, 10, 15: the diagonal
}

Mat4::Mat4(const Mat4 &copy)
{
	*this = copy;
}

Mat4 &Mat4::operator=(const Mat4 &assign)
{
	if (this != &assign)
	{
		for (int i = 0; i < 16; ++i)
			m[i] = assign.m[i];
	}
	return *this;
}

Mat4::~Mat4() {}

float &Mat4::at(int row, int col)
{
	return m[col * 4 + row];
}

float Mat4::at(int row, int col) const
{
	return m[col * 4 + row];
}

const float *Mat4::data() const
{
	return m;
}

Mat4 Mat4::operator*(const Mat4 &other) const
{
	Mat4 result;

	for (int row = 0; row < 4; ++row)
	{
		for (int col = 0; col < 4; ++col)
		{
			float sum = 0.0f;
			for (int k = 0; k < 4; ++k)
				sum += at(row, k) * other.at(k, col);
			result.at(row, col) = sum;
		}
	}
	return result;
}

Mat4 Mat4::identity()
{
	return Mat4();
}

Mat4 Mat4::translate(const Vec3 &offset)
{
	Mat4 r;

	r.at(0, 3) = offset.x;
	r.at(1, 3) = offset.y;
	r.at(2, 3) = offset.z;
	return r;
}

Mat4 Mat4::scale(const Vec3 &factors)
{
	Mat4 r;

	r.at(0, 0) = factors.x;
	r.at(1, 1) = factors.y;
	r.at(2, 2) = factors.z;
	return r;
}

Mat4 Mat4::rotateX(float angle)
{
	Mat4 r;
	float c = std::cos(angle);
	float s = std::sin(angle);

	r.at(1, 1) = c;
	r.at(1, 2) = -s;
	r.at(2, 1) = s;
	r.at(2, 2) = c;
	return r;
}

Mat4 Mat4::rotateY(float angle)
{
	Mat4 r;
	float c = std::cos(angle);
	float s = std::sin(angle);

	r.at(0, 0) = c;
	r.at(0, 2) = s;
	r.at(2, 0) = -s;
	r.at(2, 2) = c;
	return r;
}

Mat4 Mat4::rotateZ(float angle)
{
	Mat4 r;
	float c = std::cos(angle);
	float s = std::sin(angle);

	r.at(0, 0) = c;
	r.at(0, 1) = -s;
	r.at(1, 0) = s;
	r.at(1, 1) = c;
	return r;
}

// fovY is the vertical field of view, aspect is width / height
Mat4 Mat4::perspective(float fovY, float aspect, float zNear, float zFar)
{
	Mat4 r;
	float f = 1.0f / std::tan(fovY / 2.0f);

	r.at(0, 0) = f / aspect;
	r.at(1, 1) = f;
	r.at(2, 2) = (zFar + zNear) / (zNear - zFar);
	r.at(2, 3) = (2.0f * zFar * zNear) / (zNear - zFar);
	r.at(3, 2) = -1.0f;
	r.at(3, 3) = 0.0f;
	return r;
}

// moves the world so the camera sits at the origin looking down -Z
Mat4 Mat4::lookAt(const Vec3 &eye, const Vec3 &target, const Vec3 &up)
{
	Vec3 forward = (target - eye).normalize();
	Vec3 right = forward.cross(up).normalize();
	Vec3 trueUp = right.cross(forward);
	Mat4 r;

	r.at(0, 0) = right.x;
	r.at(0, 1) = right.y;
	r.at(0, 2) = right.z;
	r.at(1, 0) = trueUp.x;
	r.at(1, 1) = trueUp.y;
	r.at(1, 2) = trueUp.z;
	r.at(2, 0) = -forward.x;
	r.at(2, 1) = -forward.y;
	r.at(2, 2) = -forward.z;
	r.at(0, 3) = -right.dot(eye);
	r.at(1, 3) = -trueUp.dot(eye);
	r.at(2, 3) = forward.dot(eye);
	return r;
}
