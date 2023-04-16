#include "BS_thread_pool.hpp"
#include "hittable.hpp"
#include <algorithm>
#include <array>
#include <cmath>

void hit_record::set_face_normal(const ray &r, const v4 &o_normal) {
  front_face = v4_dot_macro(r.direction, o_normal) < 0;
  normal = front_face ? o_normal : -o_normal;
}

__attribute((hot)) bool hitlist_hit(const size_t length, hittable ** list, const ray &r, float t_min,
                 float t_max, hit_record &rec) {
  bool hit_any = false;
  float closest_so_far = t_max;
  hit_record temp_rec;

  for (int i = 0; i < length; i++) {
    if (list[i]->hit(r, t_min, closest_so_far, temp_rec)) {
      hit_any = true;
      closest_so_far = temp_rec.t;
      rec = temp_rec;
    }
  }

  return hit_any;
}
