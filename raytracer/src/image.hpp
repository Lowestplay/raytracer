#pragma once

#include <string>
#include <vector>

#include "vec3.hpp"

// RGB image stored row by row, with colour components in [0, 1].
class Image {
public:
    Image(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }

    void set_pixel(int x, int y, const Color& c);
    const Color& pixel(int x, int y) const;

    // Writes an 8-bit PNG. Returns false if the file could not be written.
    bool write_png(const std::string& path) const;

private:
    int width_;
    int height_;
    std::vector<Color> pixels_;
};
