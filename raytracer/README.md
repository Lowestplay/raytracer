# Raytracer

A physically based path tracer written from scratch in C++17, with no dependencies beyond a PNG writer.
Each feature is backed by the maths it implements and by a measurement.

<!-- Replace with your best render once you have one -->
![Latest render](renders/latest.png)

## Build and run

Requirements: a C++17 compiler (MSVC 2022, GCC 11+ or Clang 14+), CMake 3.20+ and Git.

```bash
cmake --preset default        # configure (downloads stb and doctest)
cmake --build --preset default
ctest --preset default        # run the unit tests
```

Then run the renderer (the output file name is optional):

```bash
build/Release/raytracer.exe render.png   # Windows (MSVC)
build/raytracer render.png               # Linux / macOS
```

In VS Code, open the folder, accept the recommended extensions (C/C++, CMake Tools), pick the `Release` preset, then use **Build** and **Run** in the status bar.

## Roadmap

- [x] One ray per pixel from a pinhole camera, PNG output
- [ ] Ray-sphere, ray-plane and ray-triangle intersections
- [ ] Materials: diffuse (Lambertian), metal, glass (reflection and refraction)
- [ ] Path tracing: global illumination by Monte Carlo sampling, anti-aliasing
- [ ] Load `.obj` meshes and accelerate them with a bounding volume hierarchy (BVH)
- [ ] Multithreaded rendering

## The maths behind it

<!-- Write each section yourself as you implement it: derive the formula, then link to the code. -->

### Rays and the camera
A ray is the half-line P(t) = O + t·d, t ≥ 0. Each pixel (i, j) maps to a point on a viewport placed at distance 1 in front of the camera; the ray goes from the camera centre through that point.

### Ray-sphere intersection
_To write: substitute P(t) into |P − C|² = r², solve the quadratic in t, discuss the sign of the discriminant._

### Reflection and refraction
_To write: mirror reflection r = d − 2(d·n)n, Snell-Descartes law, Schlick's approximation._

### Monte Carlo integration
_To write: why averaging N random samples converges, and why noise decreases as 1/√N._

### Bounding volume hierarchy
_To write: how the tree is built, ray-box test (slab method), why cost goes from O(n) to about O(log n)._

## Benchmarks

<!-- Measure on the same scene each time; note your CPU. -->

| Scene | Triangles | Samples/pixel | Naive | BVH | BVH + threads |
| --- | --- | --- | --- | --- | --- |
| _to fill_ | | | | | |

## What I learned and current limits

_To write at the end: what was hard, what you would do differently, what is still missing._

## License

MIT, see [LICENSE](LICENSE).
