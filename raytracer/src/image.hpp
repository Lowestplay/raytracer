#pragma once

#include <string>
#include <vector>

#include "vec3.hpp"

// Image RVB stockée ligne par ligne, avec des composantes de couleur dans [0, 1].
class Image {
public:
    Image(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }

    void set_pixel(int x, int y, const Color& c);
    const Color& pixel(int x, int y) const;

    // Écrit un PNG 8 bits. Renvoie false si le fichier n'a pas pu être écrit.
    bool write_png(const std::string& path) const;

private:
    int width_;
    int height_;
    std::vector<Color> pixels_;
};
