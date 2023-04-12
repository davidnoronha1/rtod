#include "hittable.hpp"

void hit_record::set_face_normal(const ray &r, const v4 &o_normal) {
  front_face = v4_dot(r.direction, o_normal) < 0;
  normal = front_face ? o_normal : -o_normal;
}

bool hitlist_hit(const std::vector<std::shared_ptr<hittable>> &list, const ray & r, double t_min, double t_max, hit_record &rec) {
	hit_record temp_rec;
	bool hit_any = false;
	auto closest_so_far = t_max;

	for (const auto &obj : list) {
		if (obj->hit(r, t_min, closest_so_far, temp_rec)) {
			hit_any = true;
			closest_so_far = temp_rec.t;
			rec = temp_rec;
		}
	}

	return hit_any;
}
