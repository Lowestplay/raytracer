#include "image.hpp"

#include <algorithm>
#include <cstdint>
#include <stdexcept>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

Image::Image(int width, int height) : width_(width), height_(height) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Image dimensions must be positive");
    }
    pixels_.resize(static_cast<std::size_t>(width) * static_cast<std::size_t>(height));
}

void Image::set_pixel(int x, int y, const Color& c) {
    pixels_.at(static_cast<std::size_t>(y) * width_ + x) = c;
}

const Color& Image::pixel(int x, int y) const {
    return pixels_.at(static_cast<std::size_t>(y) * width_ + x);
}

namespace {
// Convertit une composante de [0, 1] en octet [0, 255] (les valeurs hors limites sont bornées).
std::uint8_t to_byte(double component) {
    const double clamped = std::clamp(component, 0.0, 0.999);
    return static_cast<std::uint8_t>(256.0 * clamped);
}
}  // namespace

bool Image::write_png(const std::string& path) const {
    std::vector<std::uint8_t> bytes;
    bytes.reserve(pixels_.size() * 3);
    for (const Color& c : pixels_) {
        bytes.push_back(to_byte(c.x));
        bytes.push_back(to_byte(c.y));
        bytes.push_back(to_byte(c.z));
    }
    return stbi_write_png(path.c_str(), width_, height_, 3, bytes.data(), width_ * 3) != 0;
}
