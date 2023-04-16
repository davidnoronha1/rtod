#include "sphere.hpp"
#include "ray.hpp"
#include <cmath>


bool sphere::hit(const ray r, const float t_min, const float t_max, hit_record &rec) const noexcept {
	const v4 oc = r.origin - center;
	const float a = v4_dot_macro(r.direction, r.direction);
	const float half_b = v4_dot_macro(oc, r.direction);
	const float c = v4_dot_macro(oc, oc) - radius*radius;
	const float discriminant = half_b*half_b - a*c;

	if (discriminant < 0)
		return false;
	
	// discriminant always positive
	const float sqrtD = sqrtf(discriminant);

	float root = (-half_b - sqrtD) / (a);
	if (root < t_min || root > t_max) {
		root =  (-half_b + sqrtD) / (a);
		if (root < t_min || root > t_max)
			return false;
	}

	rec.t = root;
	rec.pt = r.origin + root*r.direction;
	const   v4 o_normal = (rec.pt - center) / radius;
	const bool ff       = v4_dot_macro(r.direction, o_normal) < 0;
	rec.front_face = ff;
	rec.normal = ff ? o_normal : -o_normal;
	rec.mat_ptr = mat_ptr;

	return true;
}
