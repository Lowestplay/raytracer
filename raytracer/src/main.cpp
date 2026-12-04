// Point d'entrée du renderer : lance un rayon par pixel depuis la caméra et écrit un PNG.
// Avancement (voir la feuille de route du README) : caméra et ciel en dégradé, puis une
// sphère colorée selon sa normale. Prochaine étape : plusieurs objets et un sol.

#include <chrono>
#include <iostream>
#include <limits>
#include <string>

#include "image.hpp"
#include "ray.hpp"
#include "sphere.hpp"
#include "vec3.hpp"

namespace {

Color sky_color(const Ray& r) {
    // Mélange du blanc et du bleu clair selon la hauteur du rayon (y dans [-1, 1]).
    const Vec3 dir = unit_vector(r.direction());
    const double a = 0.5 * (dir.y + 1.0);
    return (1.0 - a) * Color(1.0, 1.0, 1.0) + a * Color(0.5, 0.7, 1.0);
}

// Couleur vue le long d'un rayon : la sphère colorée par sa normale si elle est touchée,
// sinon le ciel.
Color ray_color(const Ray& r, const Sphere& sphere) {
    const double t_min = 0.0;  // t < 0 : le point serait derrière la caméra
    const double t_max = std::numeric_limits<double>::infinity();
    const std::optional<double> t = sphere.hit(r, t_min, t_max);
    if (t) {
        const Point3 hit_point = r.at(*t);
        // Sur la sphère, |hit_point - centre| = rayon : diviser par le rayon donne un vecteur unitaire.
        const Vec3 normal = (hit_point - sphere.center()) / sphere.radius();
        // Passe chaque composante de [-1, 1] à [0, 1] pour l'afficher comme une couleur.
        return 0.5 * (normal + Color(1.0, 1.0, 1.0));
    }
    return sky_color(r);
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::string output = argc > 1 ? argv[1] : "render.png";

    // Image
    const double aspect_ratio = 16.0 / 9.0;
    const int width = 800;
    const int height = static_cast<int>(width / aspect_ratio);

    // Caméra : œil à l'origine, regard vers -z, écran virtuel de 2 unités de haut à une distance de 1.
    const double focal_length = 1.0;
    const double viewport_height = 2.0;
    const double viewport_width = viewport_height * (static_cast<double>(width) / height);
    const Point3 camera_center(0.0, 0.0, 0.0);

    // viewport_u et viewport_v longent les bords de l'écran ; pixel_du et pixel_dv sont
    // l'écart entre deux pixels voisins.
    const Vec3 viewport_u(viewport_width, 0.0, 0.0);
    const Vec3 viewport_v(0.0, -viewport_height, 0.0);
    const Vec3 pixel_du = viewport_u / width;
    const Vec3 pixel_dv = viewport_v / height;
    const Point3 viewport_upper_left =
        camera_center - Vec3(0.0, 0.0, focal_length) - viewport_u / 2 - viewport_v / 2;
    // Centre du pixel en haut à gauche (décalé d'un demi-pixel depuis le coin).
    const Point3 pixel00 = viewport_upper_left + 0.5 * (pixel_du + pixel_dv);

    // Scène : une sphère centrée devant la caméra, sur le plan de l'écran (z = -1).
    // Vu de la caméra, son bord fait un angle asin(0,5 / 1) = 30°, donc sur l'écran
    // son disque a un rayon tan(30°) ≈ 0,577 : environ 58 % de la hauteur de l'image.
    const Sphere sphere(Point3(0.0, 0.0, -1.0), 0.5);

    // Rendu : un rayon par pixel, de la caméra vers le centre du pixel.
    const auto start = std::chrono::steady_clock::now();
    Image image(width, height);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const Point3 pixel_center = pixel00 + x * pixel_du + y * pixel_dv;
            const Ray r(camera_center, pixel_center - camera_center);
            image.set_pixel(x, y, ray_color(r, sphere));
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
