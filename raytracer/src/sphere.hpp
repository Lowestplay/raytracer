#pragma once

#include <cmath>
#include <optional>

#include "ray.hpp"
#include "vec3.hpp"

// Sphere of the given centre and radius.
class Sphere {
public:
    Sphere(const Point3& center, double radius) : center_(center), radius_(radius) {}

    const Point3& center() const { return center_; }
    double radius() const { return radius_; }

    // Returns the smallest t in [t_min, t_max] where the ray meets the sphere,
    // or std::nullopt if it misses.
    // Solves |O + tD - C|^2 = r^2, i.e. a t^2 - 2h t + c = 0 with h = D.(C - O).
    std::optional<double> hit(const Ray& r, double t_min, double t_max) const {
        const Vec3 oc = center_ - r.origin();
        const double a = r.direction().length_squared();
        const double h = dot(r.direction(), oc);
        const double c = oc.length_squared() - radius_ * radius_;
        const double discriminant = h * h - a * c;
        if (discriminant < 0.0) return std::nullopt;

        const double sqrt_d = std::sqrt(discriminant);
        double t = (h - sqrt_d) / a;  // nearest root first
        if (t < t_min || t > t_max) {
            t = (h + sqrt_d) / a;
            if (t < t_min || t > t_max) return std::nullopt;
        }
        return t;
    }

private:
    Point3 center_;
    double radius_;
};
