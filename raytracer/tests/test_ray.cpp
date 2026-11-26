#include <doctest/doctest.h>

#include "image.hpp"
#include "ray.hpp"

TEST_CASE("ray evaluates P(t) = origin + t * direction") {
    const Ray r(Point3(1, 2, 3), Vec3(0, 0, -1));
    const Point3 p = r.at(2.5);
    CHECK(p.x == doctest::Approx(1.0));
    CHECK(p.y == doctest::Approx(2.0));
    CHECK(p.z == doctest::Approx(0.5));
}

TEST_CASE("image stores pixels row by row") {
    Image img(4, 3);
    img.set_pixel(3, 2, Color(0.25, 0.5, 1.0));
    CHECK(img.pixel(3, 2).y == doctest::Approx(0.5));
    CHECK_THROWS(Image(0, 10));
}
