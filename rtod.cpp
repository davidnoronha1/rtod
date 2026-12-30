#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>
#include <atomic>

#include <cmath>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <string>
#include <ctime>
#include <immintrin.h>

#include "src/tigr.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "src/stb_image_write.h"

#include "src/cam.hpp"
#include "src/hittable.hpp"
#include "src/mat.hpp"
#include "src/ray.hpp"
#include "src/sphere.hpp"
#include "src/v4.hpp"

#include "src/v3compat.hpp"

// Image
const float aspect_ratio = 3.0 / 2.0; // 16.0 / 9.0;
const int image_width = 1200;
const int image_height = static_cast<int>(image_width / aspect_ratio);
int samples_per_pixel = 500;
const int max_depth = 50;

const v4 lookfrom = {13, 2, 3, 0};
const v4 lookat = {0, 0, 0, 0};
const v4 vup = {0, 1, 0, 0};
const float dist_to_focus = 10.0; // v4_magnitude(lookfrom-lookat);
const float aperture = 0.1;

camera cam(lookfrom, lookat, vup, 20, aspect_ratio, aperture, dist_to_focus);

// RECURSIVE
hittable **list;
size_t list_length;
v4 ray_color(const ray &r, int depth = max_depth) {

  if (depth <= 0)
    return (v4){0, 0, 0, 0};

  hit_record rec;

  if (hitlist_hit(list_length, list, r, 0.001, INFINITY, rec)) {
    ray scattered;
    v4 attenuation;
    if (rec.mat_ptr->scatter(r, rec, attenuation, scattered))
      return attenuation * ray_color(scattered, depth - 1);
    return (v4){0, 0, 0, 0};
  }

  const v4 udir = v4_unit(r.direction);
  const float t = 0.5f * (udir[1] + 1.0f);
  return (1.0f - t) * (v4){1.0f, 1.0f, 1.0f, 0} + t * (v4){0.5f, 0.7f, 1.0f, 0};
}

static void usage(const char *argv0) {
  std::cerr << "usage: " << argv0
            << " [--headless] [-s samples_per_pixel] [-o output.png]\n"
               "  --headless  render without opening a preview window\n"
               "  -s N        samples per pixel (default 500)\n"
               "  -o FILE     output PNG path (default render.png)\n";
}

int main(int argc, char **argv) {
  bool headless = false;
  const char *output = "render.png";
  for (int i = 1; i < argc; i++) {
    const std::string arg = argv[i];
    if (arg == "--headless" || arg == "-n") {
      headless = true;
    } else if (arg == "-s" && i + 1 < argc) {
      samples_per_pixel = std::atoi(argv[++i]);
    } else if (arg == "-o" && i + 1 < argc) {
      output = argv[++i];
    } else {
      usage(argv[0]);
      return arg == "-h" || arg == "--help" ? 0 : 1;
    }
  }
  if (samples_per_pixel < 1) {
    usage(argv[0]);
    return 1;
  }

  srand48(time(NULL));
  v4_init_rand_cache();
  Tigr *window = nullptr;
  if (!headless)
    window = tigrWindow(image_width, image_height, "rtod",
                        image_width > 1600 ? 0 : TIGR_2X);
  auto pixbuf = new unsigned char[image_height * image_width * 4]();
  Tigr bitmap = {.w = image_width,
                 .h = image_height,
                 .cx = 0,
                 .cy = 0,
                 .cw = -1,
                 .ch = -1,
                 .pix = (TPixel*)pixbuf,
                 .handle = nullptr,
                 .blitMode = TIGR_KEEP_ALPHA};

  auto thrd = std::thread([&]() {
    std::vector<hittable *> world;

    auto ground_material = new lambertian(color(0.5, 0.5, 0.5));
    world.emplace_back(new sphere(point3(0, -1000, 0), 1000, ground_material));

    for (int a = -11; a < 11; a++) {
      for (int b = -11; b < 11; b++) {
        auto choose_mat = drand48();
        v4 center = {a + (float)0.9 * (float)drand48(), (float)0.2,
                     b + (float)0.9 * (float)drand48(), 0};

        if (v4_magnitude(center - point3(4, 0.2, 0)) > 0.9) {
          material *sphere_material = nullptr;

          if (choose_mat < 0.8) {
            // diffuse
            auto albedo = v4_rand() * v4_rand();
            sphere_material = new lambertian(albedo);
            world.emplace_back(new sphere(center, 0.2, sphere_material));
          } else if (choose_mat < 0.95) {
            // metal
            auto albedo = v4_rand(0.5, 1);
            auto fuzz = 0 + (0.5 - 0) * drand48(); // random_float(0, 0.5);
            sphere_material = new metal(albedo, fuzz);
            world.emplace_back(new sphere(center, 0.2, sphere_material));
          } else {
            // glass
            sphere_material = new dielectric(1.5);
            world.emplace_back(new sphere(center, 0.2, sphere_material));
          }
        }
      }
    }

    auto material1 = new dielectric(1.5);
    world.emplace_back(new sphere(point3(0, 1, 0), 1.0, material1));

    auto material2 = new lambertian(color(0.4, 0.2, 0.1));
    world.emplace_back(new sphere(point3(-4, 1, 0), 1.0, material2));

    auto material3 = new metal(color(0.7, 0.6, 0.5), 0.0);
    world.emplace_back(new sphere(point3(4, 1, 0), 1.0, material3));

    std::cout << "T: " << world.size() << std::endl;

    const v4 color_hbound = {0.999, 0.999, 0.999, 0.999};
    const v4 color_lbound = {0, 0, 0, 0.999};
    const v4 gamma_correct = _mm_rsqrt_ps(
        (v4){(float)samples_per_pixel, (float)samples_per_pixel,
             (float)samples_per_pixel, 1});

    list_length = world.size();
    list = world.data();

    const auto start = std::chrono::high_resolution_clock::now();

#pragma omp parallel for collapse(2)
    for (int j = 0; j < image_height; j++) {
      for (int i = 0; i < image_width; i++) {
        v4 color = {0, 0, 0, 0};

        for (int s = 0; s < samples_per_pixel; s++) {
          const auto u = (i + drand48_from_cache()) / (image_width - 1);
          const auto v = (j + drand48_from_cache()) / (image_height - 1);
          const ray r = cam.get_ray(u, v);
          color += ray_color(r);
        }

        color = _mm_sqrt_ps((__m128)color);
        color *= gamma_correct;

        color = _mm_min_ps(color, color_hbound);
        color = _mm_max_ps(color, color_lbound);
        color *= 256;
        const __m128i t0 = _mm_cvtps_epi32(color);
        const __m128i t1 = _mm_packus_epi32(t0, t0);
        const __m128i t2 = _mm_packus_epi16(t1, t1);

        // Store exactly one RGBA8 pixel (4 bytes); rows are flipped so +y is up.
        const int rgba = _mm_cvtsi128_si32(t2);
        std::memcpy(&pixbuf[((image_height - j - 1) * image_width + i) * 4],
                    &rgba, sizeof(rgba));
      }
    }

    const auto end = std::chrono::high_resolution_clock::now();
    std::cout << "\nGeneration Finished in "
              << std::chrono::duration_cast<std::chrono::milliseconds>(end -
                                                                       start)
                     .count()
              << "ms" << std::endl;

    for (auto &ptr : world) {
      delete ptr;
    }
  });

  // Live preview: keep blitting the framebuffer while the render thread fills
  // it in. Closing the window waits for the render to finish.
  if (window) {
    while (!tigrClosed(window)) {
      tigrBlit(window, &bitmap, 0, 0, 0, 0, image_width, image_height);
      tigrUpdate(window);
    }
  }

  thrd.join();
  if (!stbi_write_png(output, image_width, image_height, 4, (void *)pixbuf,
                      image_width * 4)) {
    std::cerr << "failed to write " << output << std::endl;
  } else {
    std::cout << "Wrote " << output << std::endl;
  }
  delete[] pixbuf;
  if (window)
    tigrFree(window);
  return 0;
}
