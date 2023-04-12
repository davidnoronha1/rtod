#include "sphere.hpp"
#include "ray.hpp"
#include <cmath>

bool sphere::hit(const ray &r, double t_min, double t_max, hit_record &rec) const {
	const v4 oc = r.origin - center;
	const auto a = v4_dot(r.direction, r.direction);
	const auto b = 2.0 * v4_dot(oc, r.direction);
	const auto c = v4_dot(oc, oc) - radius*radius;
	const auto discriminant = b*b - 4*a*c;

	if (discriminant < 0)
		return false;
	const auto sqrtD = std::sqrt(discriminant);

	auto root = (-b - sqrtD) / (2.0 * a);
	if (root < t_min || root > t_max) {
		root =  (-b + sqrtD) / (2.0 * a);
		if (root < t_min || root > t_max)
			return false;
	}

	rec.t = root;
	rec.pt = r.at(rec.t);
	const v4 o_normal = (rec.pt - center) / radius;
	rec.set_face_normal(r, o_normal);
	rec.material = material;

	return true;
}
