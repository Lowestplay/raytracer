// Step 1 of the roadmap: cast one ray per pixel from a camera and write a PNG.
// The scene is still empty: every ray hits the sky, drawn as a vertical gradient.
// Next step: add a sphere (see README, "Roadmap").

#include <chrono>
#include <iostream>
#include <string>

#include "image.hpp"
#include "ray.hpp"
#include "vec3.hpp"

namespace {

Color sky_color(const Ray& r) {
    // Blend white and light blue according to the ray's height (y in [-1, 1]).
    const Vec3 dir = unit_vector(r.direction());
    const double a = 0.5 * (dir.y + 1.0);
    return (1.0 - a) * Color(1.0, 1.0, 1.0) + a * Color(0.5, 0.7, 1.0);
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::string output = argc > 1 ? argv[1] : "render.png";

    // Image
    const double aspect_ratio = 16.0 / 9.0;
    const int width = 800;
    const int height = static_cast<int>(width / aspect_ratio);

    // Camera: eye at the origin, looking down -z, viewport 2 units high at distance 1.
    const double focal_length = 1.0;
    const double viewport_height = 2.0;
    const double viewport_width = viewport_height * (static_cast<double>(width) / height);
    const Point3 camera_center(0.0, 0.0, 0.0);

    const Vec3 viewport_u(viewport_width, 0.0, 0.0);
    const Vec3 viewport_v(0.0, -viewport_height, 0.0);
    const Vec3 pixel_du = viewport_u / width;
    const Vec3 pixel_dv = viewport_v / height;
    const Point3 viewport_upper_left =
        camera_center - Vec3(0.0, 0.0, focal_length) - viewport_u / 2 - viewport_v / 2;
    const Point3 pixel00 = viewport_upper_left + 0.5 * (pixel_du + pixel_dv);

    // Render
    const auto start = std::chrono::steady_clock::now();
    Image image(width, height);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const Point3 pixel_center = pixel00 + x * pixel_du + y * pixel_dv;
            const Ray r(camera_center, pixel_center - camera_center);
            image.set_pixel(x, y, sky_color(r));
        }
    }
    const auto elapsed = std::chrono::duration<double, std::milli>(
                             std::chrono::steady_clock::now() - start).count();

    if (!image.write_png(output)) {
        std::cerr << "Could not write " << output << '\n';
        return 1;
    }
    std::cout << "Rendered " << width << 'x' << height << " in " << elapsed << " ms -> "
              << output << '\n';
    return 0;
}
