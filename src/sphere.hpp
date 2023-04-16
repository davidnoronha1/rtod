#pragma once
#include "hittable.hpp"
#include "mat.hpp"

class sphere : public hittable {
	v4 center;
	float radius;
	material* mat_ptr;
	public:
		~sphere() { delete mat_ptr; };
		sphere(const v4 &c, float r, material* _m) : center(c), radius(r), mat_ptr(_m) {};
		virtual bool hit(const ray r, const float t_min, const float t_max, hit_record &) const noexcept override;
};
