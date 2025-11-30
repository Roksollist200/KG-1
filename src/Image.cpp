#define _CRT_SECURE_NO_WARNINGS
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION

#include "../include/stb_image.h"
#include "../include/stb_image_write.h"
#include "../include/Image.h"
#include <cstring>
#include <stdexcept>

// Если метод реализован не полностью, в него будет добавлен комментарий вида
// TODO: implement the method

Image::Image() = default;

Image::Image(int width, int height, int nChannels)
	: m_width(width), m_height(height), m_nChannels(nChannels) {
	if (width > 0 && height > 0 && nChannels > 0) {
		m_size = static_cast<size_t>(width) * height * nChannels;
		m_data = std::make_unique<uint8_t[]>(m_size);
		std::memset(m_data.get(), 255, m_size);
	}
	//else {
		//throw std::invalid_argument("Invalid image dimensions or channels");
//}

	// TODO: implement the method
	
}

Image::Image(const std::string& filepath) {
	if (!isRead(filepath)) {
		throw std::runtime_error("Failed to load image: " + filepath);
	}
}

Image::Image(const Image& other)
	: m_width(other.m_width), m_height(other.m_height),
	m_nChannels(other.m_nChannels), m_size(other.m_size) {
	if (other.m_data) {
		m_data = std::make_unique<uint8_t[]>(m_size);
		std::memcpy(m_data.get(), other.m_data.get(), m_size);
	}
		
	// TODO: implement the method
	// std::memcpy(m_data.get(), other.m_data.get(), m_size);
}

Image& Image::operator=(const Image& other) {
	if (this == &other) return *this;
	m_width = other.m_width;
	m_height = other.m_height;
	m_nChannels = other.m_nChannels;
	m_size = other.m_size;
	if (other.m_data) {
		m_data = std::make_unique<uint8_t[]>(m_size);
		std::memcpy(m_data.get(), other.m_data.get(), m_size);
	} else {
		m_data.reset();
	}

	// TODO: implement the method

	return *this;
}

bool Image::isRead(const std::string& filepath) {
	int w, h, n;
	unsigned char* raw = stbi_load(filepath.c_str(), &w, &h, &n, 0);
	if (!raw) return false;
	m_width = w;
	m_height = h;
	m_nChannels = n;
	m_size = static_cast<size_t>(w) * h * n;
	m_data = std::make_unique<uint8_t[]>(m_size);


	// TODO: implement the method

	std::memcpy(m_data.get(), raw, m_size);
	stbi_image_free(raw);
	return true;
}

bool Image::isWrite(const std::string& filepath) const {
	if (!m_data) return false;
	return stbi_write_png(filepath.c_str(), m_width, m_height, m_nChannels, m_data.get(), m_width * m_nChannels) != 0;
}

void Image::setColor(int x, int y, int r, int g, int b) {
	if (x < 0 || x >= m_width || y < 0 || y >= m_height) {
		return;
	}
	int index = (y * m_width + x) * m_nChannels;
	m_data[index] = static_cast<uint8_t>(r);
	m_data[index + 1] = static_cast<uint8_t>(g);
	m_data[index + 2] = static_cast<uint8_t>(b);

	
	// TODO: implement the method
	
	// Изображение представляет собой матрицу, но упакованной в массив. Подсказка - подумать, как от [x][y], перейти к [index]
}

void Image::getColor(int x, int y, int& r, int& g, int& b) const {
	if (x < 0 || x >= m_width || y < 0 || y >= m_height) {
		r = g = b = 0;
		return;
	}
	int index = (y * m_width + x) * m_nChannels;
	r = m_data[index + 0];

	if (m_nChannels > 1)
		g = m_data[index + 1];
	else
		g = r;

	if (m_nChannels > 2)
		b = m_data[index + 2];
	else
		b = r;
	// Изображение представляет собой матрицу, но упакованной в массив. Подсказка - подумать, как от [x][y], перейти к [index]
}
