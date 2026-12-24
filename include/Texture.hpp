/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Texture.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaparic <alaparic@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 12:25:23 by alaparic          #+#    #+#             */
/*   Updated: 2026/12/22 10:08:54 by alaparic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TEXTURE_HPP_
#define TEXTURE_HPP_

#include <string>
#include <vector>

class Texture
{
private:
	unsigned int _id;

	static std::vector<unsigned char> readBmp(const std::string &path, int &width, int &height);

public:
	explicit Texture(const std::string &path);
	Texture(const Texture &) = delete;
	Texture &operator=(const Texture &) = delete;
	~Texture();

	void bind() const;
};

#endif
