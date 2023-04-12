#pragma once
#include "ray.hpp"
#include "v4.hpp"
#include <cmath>

struct camera {
private:
  v4 origin, horizontal, vertical, lower_left_corner;

public:
  ray get_ray(double u, double v) const {
    return {.origin = origin,
            .direction =
                lower_left_corner + u * horizontal + v * vertical - origin};
  }

  camera(const double vfov, const double aspect_ratio) {
    const auto theta = (M_PI / 180) * vfov;
    const auto h = tan(theta / 2);
    const auto viewport_height = 2.0 * h;
    const auto viewport_width = aspect_ratio * viewport_height;
    const auto focal_length = 1.0;

    origin = (v4){0, 0, 0, 0};
    horizontal = (v4){viewport_width, 0, 0, 0};
    vertical = (v4){0, viewport_height, 0, 0};
    lower_left_corner =
        origin - horizontal / 2 - vertical / 2 - (v4){0, 0, focal_length, 0};
  }
};
