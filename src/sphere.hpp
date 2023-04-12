#pragma once
#include "hittable.hpp"

class sphere : public hittable {
	v4 center;
	double radius;
	std::shared_ptr<material> material;
	public:
		sphere(const v4 &c, double r, std::shared_ptr<struct material> _m) : center(c), radius(r), material(_m) {};
		virtual bool hit(const ray &r, double t_min, double t_max, hit_record &rec) const override;
};
