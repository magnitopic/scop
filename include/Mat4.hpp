/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Mat4.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaparic <alaparic@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 01:14:55 by alaparic          #+#    #+#             */
/*   Updated: 2026/12/16 13:21:44 by alaparic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAT4_HPP_
#define MAT4_HPP_

#include <iostream>
#include "Vec3.hpp"

class Mat4
{
private:
	float m[16];

public:
	Mat4();
	Mat4(const Mat4 &copy);
	Mat4 &operator=(const Mat4 &assign);
	~Mat4();

	float &at(int row, int col);
	float at(int row, int col) const;
	const float *data() const;

	Mat4 operator*(const Mat4 &other) const;

	static Mat4 identity();
	static Mat4 translate(const Vec3 &offset);
	static Mat4 scale(const Vec3 &factors);
	static Mat4 rotateX(float angle);
	static Mat4 rotateY(float angle);
	static Mat4 rotateZ(float angle);
	static Mat4 perspective(float fovY, float aspect, float zNear, float zFar);
	static Mat4 lookAt(const Vec3 &eye, const Vec3 &target, const Vec3 &up);
};

#endif
