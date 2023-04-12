#include <iostream>
#include <thread>
#include <vector>

#include <cmath>
#include <cstdlib>
#include <ctime>
#include <immintrin.h>

#include "src/tigr.h"

#include "src/cam.hpp"
#include "src/hittable.hpp"
#include "src/mat.hpp"
#include "src/ray.hpp"
#include "src/sphere.hpp"
#include "src/v4.hpp"

// Image
const double aspect_ratio = 16.0 / 9.0;
const int image_width = 400;
const int image_height = static_cast<int>(image_width / aspect_ratio);
const int samples_per_pixel = 100;
const int max_depth = 50;

camera cam(90.0, aspect_ratio);

v4 ray_color(std::vector<std::shared_ptr<hittable>> &world, const ray &r,
             int depth = max_depth) {

  if (depth <= 0)
    return {0, 0, 0, 0};

  hit_record rec;
  // fix shadow acne
  if (hitlist_hit(world, r, 0.001, INFINITY, rec)) {
    ray scattered;
    v4 attenuation;
    if (rec.material->scatter(r, rec, attenuation, scattered))
      return attenuation * ray_color(world, scattered, depth - 1);
    return {0, 0, 0, 0};
  }

  const v4 udir = v4_unit(r.direction);
  const auto t = 0.5 * (udir[1] + 1.0);
  return (1.0 - t) * (v4){1, 1, 1, 0} + t * (v4){0.5, 0.7, 1.0, 0};
}

int main(int argc, char **argv) {

  srand48(time(NULL));

  Tigr *window = tigrWindow(image_width, image_height, "AA", TIGR_2X);
  Tigr *bitmap = tigrBitmap(image_width, image_height);
  TPixel *pixbuf = bitmap->pix;

  auto thrd = std::thread([&]() {
    const auto mat_ground =
        std::make_shared<lambertian>((v4){0.8, 0.8, 0.0, 0});
    const auto mat_center = std::make_shared<lambertian>((v4){0.1,0.2,0.5,0});
    const auto mat_left = std::make_shared<dielectric>(1.5);
    const auto mat_right = std::make_shared<metal>((v4){0.8, 0.6, 0.2, 0}, 0.0);

	const auto R = cos(M_PI_4);
    std::vector<std::shared_ptr<hittable>> world;
    world.emplace_back(std::make_shared<sphere>((v4){0.0, -100.5, -1.0, 0},
                                                100.0, mat_ground));
    world.emplace_back(std::make_shared<sphere>((v4){0.0, 0.0, -1.0, 0}, 0.5,
                                                mat_center));
    world.emplace_back(
        std::make_shared<sphere>((v4){-1.0, 0.0, -1.0, 0}, 0.5, mat_left));
    world.emplace_back(std::make_shared<sphere>((v4){-1.0, 0.0, -1.0, 0}, -0.4,
                                                mat_left));
    world.emplace_back(
        std::make_shared<sphere>((v4){1.0, 0.0, -1.0, 0}, 0.5, mat_right));

    for (int j = image_height - 1; j >= 0; --j) {
      for (int i = 0; i < image_width; ++i) {
        v4 color = {0, 0, 0, 0};

#pragma unroll
        for (int s = 0; s < samples_per_pixel; ++s) {
          const auto u = (i + drand48()) / (image_width - 1);
          const auto v = (j + drand48()) / (image_height - 1);
          const ray r = cam.get_ray(u, v);
          color += ray_color(world, r);
        }

        color /= samples_per_pixel;
        color = _mm256_sqrt_pd((__m256)color);
        // TODO: check the asm of the following, should be 2 ops
        color = color > 0.999 ? 0.999 : color;
        color = color < 0.0 ? 0.0 : color;
        color *= 256;

        (*pixbuf++) = {.r = (unsigned char)color[0],
                       .g = (unsigned char)color[1],
                       .b = (unsigned char)color[2],
                       .a = 0xff};
      }
    }
  });

  while (!tigrClosed(window)) {
    tigrClear(window, {0, 0, 0, 0xff});
    tigrBlit(window, bitmap, 0, 0, 0, 0, image_width, image_height);
    tigrUpdate(window);
  }

  thrd.join();
  tigrFree(window);
  return 0;
}
