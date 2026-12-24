/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Texture.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaparic <alaparic@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 12:22:41 by alaparic          #+#    #+#             */
/*   Updated: 2026/12/24 12:43:10 by alaparic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/Texture.hpp"
#include <glad/glad.h>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <stdint.h>

static const size_t HEADER_SIZE = 54; // file header (14) + info header (40)
static const int32_t MAX_SIDE = 16384;

// BMP stores numbers as little-endian
static uint32_t readLE(const std::vector<unsigned char> &data, size_t at, int bytes)
{
	uint32_t value = 0;
	for (int i = 0; i < bytes; ++i)
		value |= static_cast<uint32_t>(data[at + i]) << (8 * i);
	return value;
}

// Returns the pixels as tightly packed BGR
std::vector<unsigned char> Texture::readBmp(const std::string &path, int &width, int &height)
{
	std::ifstream file(path.c_str(), std::ios::binary);
	if (!file.is_open())
		throw std::runtime_error("Could not open texture " + path);

	std::vector<unsigned char> data((std::istreambuf_iterator<char>(file)),
									std::istreambuf_iterator<char>());
	if (data.size() < HEADER_SIZE || data[0] != 'B' || data[1] != 'M')
		throw std::runtime_error(path + " is not a BMP file");

	uint32_t offset = readLE(data, 10, 4);
	int32_t w = static_cast<int32_t>(readLE(data, 18, 4));
	int32_t h = static_cast<int32_t>(readLE(data, 22, 4));
	uint32_t bits = readLE(data, 28, 2);
	uint32_t compression = readLE(data, 30, 4);

	if (readLE(data, 14, 4) < 40 || (bits != 24 && bits != 32) || compression != 0)
		throw std::runtime_error(path + ": only uncompressed 24 or 32 bit BMP is supported");

	// A negative height means the rows are stored top to bottom
	bool topDown = h < 0;
	if (w <= 0 || w > MAX_SIDE || h == 0 || h > MAX_SIDE || h < -MAX_SIDE)
		throw std::runtime_error(path + ": invalid image size");
	if (topDown)
		h = -h;

	size_t pixelSize = bits / 8;
	size_t stride = (w * pixelSize + 3) / 4 * 4; // rows are padded to 4 bytes
	if (offset > data.size() || data.size() - offset < stride * h)
		throw std::runtime_error(path + ": file is truncated");

	std::vector<unsigned char> pixels;
	pixels.reserve(static_cast<size_t>(w) * h * 3);
	for (int32_t row = 0; row < h; ++row)
	{
		size_t start = offset + stride * (topDown ? h - 1 - row : row);
		for (int32_t col = 0; col < w; ++col)
		{
			const unsigned char *p = &data[start + col * pixelSize];
			pixels.insert(pixels.end(), p, p + 3);
		}
	}
	width = w;
	height = h;
	return pixels;
}

Texture::Texture(const std::string &path) : _id(0)
{
	int width = 0;
	int height = 0;
	std::vector<unsigned char> pixels = readBmp(path, width, height);

	glGenTextures(1, &_id);
	glBindTexture(GL_TEXTURE_2D, _id);

	// repeat the image when UVs go outside [0, 1]
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	// our rows are not padded
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_BGR, GL_UNSIGNED_BYTE, pixels.data());
	glGenerateMipmap(GL_TEXTURE_2D);
}

Texture::~Texture()
{
	glDeleteTextures(1, &_id);
}

void Texture::bind() const
{
	glBindTexture(GL_TEXTURE_2D, _id);
}
