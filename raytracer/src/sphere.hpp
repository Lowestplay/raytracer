#pragma once

#include <cmath>
#include <optional>

#include "ray.hpp"
#include "vec3.hpp"

// Sphère définie par son centre et son rayon.
class Sphere {
public:
    Sphere(const Point3& center, double radius) : center_(center), radius_(radius) {}

    const Point3& center() const { return center_; }
    double radius() const { return radius_; }

    // Renvoie le plus petit t dans [t_min, t_max] où le rayon touche la sphère,
    // ou std::nullopt s'il la rate.
    // Résout |O + tD - C|² = r², soit a t² - 2h t + c = 0 avec h = D·(C - O)
    // (démonstration dans le README, « Intersection rayon-sphère »).
    std::optional<double> hit(const Ray& r, double t_min, double t_max) const {
        const Vec3 oc = center_ - r.origin();
        const double a = r.direction().length_squared();
        const double h = dot(r.direction(), oc);
        const double c = oc.length_squared() - radius_ * radius_;
        const double discriminant = h * h - a * c;
        if (discriminant < 0.0) return std::nullopt;  // la droite passe à côté

        const double sqrt_d = std::sqrt(discriminant);
        double t = (h - sqrt_d) / a;  // d'abord la racine la plus proche (entrée dans la sphère)
        if (t < t_min || t > t_max) {
            t = (h + sqrt_d) / a;  // sinon le point de sortie
            if (t < t_min || t > t_max) return std::nullopt;
        }
        return t;
    }

private:
    Point3 center_;
    double radius_;
};
