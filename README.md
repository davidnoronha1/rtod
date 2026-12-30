# rtod

A multithreaded, SIMD-vectorised C++ path tracer based on Peter Shirley's [*Ray Tracing in One Weekend*](https://raytracing.github.io/books/RayTracingInOneWeekend.html). It shows a live preview window while it renders.

![Final render](docs/render.png)

*The book's final scene at 1200×800 with 500 samples per pixel, rendered by this program.*

## What it does

It renders the final scene from *Ray Tracing in One Weekend*: about 480 spheres in a random field, plus three large feature spheres. It supports:

- **Materials:** Lambertian diffuse, fuzzy metal, and glass (dielectric with Schlick reflectance and total internal reflection)
- **Camera:** positionable, with field of view, defocus blur (depth of field) and anti-aliasing through jittered samples per pixel
- **Output:** recursive ray bouncing (max depth 50) with gamma correction, saved as PNG

The book's design is followed closely. The main difference is the vector layer:

- **SSE vector type.** The book's `vec3` class is replaced by a 4-wide `float` GCC/Clang vector extension (`v4`, see `src/v4.hpp`). It maps directly onto an `__m128` register. Dot products use `_mm_dp_ps`, normalisation uses `_mm_rsqrt_ss`, cross products use shuffles, and the near-zero test uses a packed compare and `_mm_testz_si128`.
- **SIMD colour pipeline.** Each pixel is gamma-corrected, clamped and converted to RGBA8 with packed SSE ops (`_mm_sqrt_ps`, `_mm_min_ps`/`_mm_max_ps`, `_mm_cvtps_epi32`, `_mm_packus_*`).
- **Precomputed random tables.** Random points in the unit sphere and unit disk, and the sample jitter values, are generated once into lookup tables (`v4_init_rand_cache`). This avoids rejection sampling in the hot loop.
- **OpenMP parallelism.** The pixel loop is a `#pragma omp parallel for collapse(2)` across all cores.
- **Live preview.** Rendering runs on a background thread. Meanwhile the main thread blits the framebuffer into a window using [TIGR](https://github.com/erkkah/tigr), so you can watch the image fill in. When you close the window, the program waits for the render to finish and writes `render.png`.

## Building

Requirements: Linux, a C++17 compiler with OpenMP (GCC or Clang), an x86-64 CPU with SSE4.1, and X11 + OpenGL development headers (for the preview window).

```sh
./build.sh            # uses $CXX (default g++)
```

or with Meson:

```sh
meson setup builddir
meson compile -C builddir
```

## Running

```sh
./rtod                          # live preview window; writes render.png when closed
./rtod --headless               # no window, just render and write render.png
./rtod --headless -s 50 -o quick.png    # fewer samples per pixel for a quick preview
```

| Option | Meaning |
|---|---|
| `--headless`, `-n` | do not open the preview window |
| `-s N` | samples per pixel (default 500) |
| `-o FILE` | output PNG path (default `render.png`) |

The scene, the resolution (1200×800) and the camera are set in `rtod.cpp`. The sphere field is randomised on every run.

Render time: the 1200×800, 500 spp image above took about 12 minutes (715 s) on a 16-thread AMD Ryzen 7 6800H, built with GCC 14 and `-Ofast -march=native -fopenmp`. A 10 spp preview takes about 23 s.

Verified: built with GCC 14.2 on Linux and rendered headless. The OpenMP runtime was linked manually because of a quirk in the local toolchain. I did not run the Meson build.

## Project structure

```
rtod.cpp            scene setup, render loop, preview window, PNG output
src/v4.hpp/.cpp     SSE 4-wide vector type and math (dot, cross, unit, reflect, refract, random)
src/v3compat.hpp    vec3/point3/color aliases mapping the book's names to v4
src/ray.hpp         ray
src/cam.hpp         camera with defocus blur
src/hittable.hpp    hittable interface and hit_record
src/hit.cpp         hit-list traversal
src/sphere.hpp/.cpp sphere intersection
src/mat.hpp         lambertian, metal and dielectric materials
src/tigr.c/.h       TIGR windowing library (third-party, public domain)
src/stb_image_write.h  PNG writer (third-party, public domain / MIT)
```

## Limitations

- There is no BVH: every ray is tested against every sphere, so render time grows linearly with the number of objects.
- The random lookup tables are small (256 entries, cycled per thread). Rendering is fast, but the sampling is correlated, so noise does not fall off as cleanly as with a real RNG.
- The `dielectric` material still calls `drand48()` directly.
- x86-64 only, because of the SSE intrinsics.

## Credits

- The algorithms, scene and overall structure follow **Peter Shirley**'s *[Ray Tracing in One Weekend](https://raytracing.github.io/books/RayTracingInOneWeekend.html)* (with Trevor David Black and Steve Hollasch). Much of the material, camera and scene code follows the book's code closely, adapted to the SIMD vector type.
- [TIGR](https://github.com/erkkah/tigr), originally by Richard Mitton (now maintained at erkkah/tigr), is used for the preview window (public domain / Unlicense).
- [stb_image_write](https://github.com/nothings/stb), by Sean Barrett, is used for PNG output (public domain / MIT).

## License

MIT, see [LICENSE](LICENSE). The *Ray Tracing in One Weekend* book code it follows is released by its authors under CC0. TIGR and stb_image_write keep their public-domain / MIT terms.
