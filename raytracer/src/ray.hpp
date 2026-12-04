#pragma once

#include "vec3.hpp"

// Un rayon est la demi-droite P(t) = origine + t * direction, pour t >= 0.
class Ray {
public:
    Ray() = default;
    Ray(const Point3& origin, const Vec3& direction) : origin_(origin), direction_(direction) {}

    const Point3& origin() const { return origin_; }
    const Vec3& direction() const { return direction_; }

    Point3 at(double t) const { return origin_ + t * direction_; }

private:
    Point3 origin_;
    Vec3 direction_;
};
