/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Vec3.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaparic <alaparic@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 01:15:56 by alaparic          #+#    #+#             */
/*   Updated: 2026/12/16 01:16:47 by alaparic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/Vec3.hpp"

Vec3::Vec3()
{
}

Vec3::Vec3(const Vec3 &copy)
{
	*this = copy;
}

Vec3 &Vec3::operator=(const Vec3 &assign)
{
	if (this != &assign)
	{
		
	}
	return *this;
}

Vec3::~Vec3() {}
