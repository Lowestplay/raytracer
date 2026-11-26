#include <doctest/doctest.h>

#include "vec3.hpp"

TEST_CASE("dot product") {
    CHECK(dot(Vec3(1, 2, 3), Vec3(4, 5, 6)) == doctest::Approx(32.0));
    CHECK(dot(Vec3(1, 0, 0), Vec3(0, 1, 0)) == doctest::Approx(0.0));
}

TEST_CASE("cross product is orthogonal to both inputs") {
    const Vec3 a(1, 2, 3), b(-2, 0.5, 4);
    const Vec3 c = cross(a, b);
    CHECK(dot(c, a) == doctest::Approx(0.0));
    CHECK(dot(c, b) == doctest::Approx(0.0));

    const Vec3 k = cross(Vec3(1, 0, 0), Vec3(0, 1, 0));
    CHECK(k.z == doctest::Approx(1.0));
}

TEST_CASE("unit vector has length 1") {
    const Vec3 u = unit_vector(Vec3(3, 4, 12));
    CHECK(u.length() == doctest::Approx(1.0));
    CHECK(u.x == doctest::Approx(3.0 / 13.0));
}
