/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Mat4.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaparic <alaparic@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 01:15:54 by alaparic          #+#    #+#             */
/*   Updated: 2026/12/16 01:17:09 by alaparic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/Mat4.hpp"

Mat4::Mat4()
{
}

Mat4::Mat4(const Mat4 &copy)
{
	*this = copy;
}

Mat4 &Mat4::operator=(const Mat4 &assign)
{
	if (this != &assign)
	{
		
	}
	return *this;
}

Mat4::~Mat4() {}
