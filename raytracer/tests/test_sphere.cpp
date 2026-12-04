#include <doctest/doctest.h>

#include <limits>

#include "ray.hpp"
#include "sphere.hpp"

namespace {
constexpr double kInf = std::numeric_limits<double>::infinity();
}

TEST_CASE("a ray aimed at the sphere's centre hits it at t = 0.5") {
    // Sphère de rayon 1 centrée en z = -2 : sa face avant est en z = -1.
    // La direction a une longueur de 2, donc z = -1 est atteint en t = 0,5.
    const Sphere sphere(Point3(0, 0, -2), 1.0);
    const Ray r(Point3(0, 0, 0), Vec3(0, 0, -2));

    const auto t = sphere.hit(r, 0.0, kInf);
    REQUIRE(t.has_value());
    CHECK(*t == doctest::Approx(0.5));

    const Point3 p = r.at(*t);
    CHECK(p.x == doctest::Approx(0.0));
    CHECK(p.y == doctest::Approx(0.0));
    CHECK(p.z == doctest::Approx(-1.0));
}

TEST_CASE("a ray shifted sideways past the radius misses the sphere") {
    // Même sphère, même direction, mais le rayon passe 1,5 unité au-dessus du centre (> rayon 1).
    const Sphere sphere(Point3(0, 0, -2), 1.0);
    const Ray r(Point3(0, 1.5, 0), Vec3(0, 0, -2));

    CHECK_FALSE(sphere.hit(r, 0.0, kInf).has_value());
}
