#pragma once
#include "v4.hpp"
#include "ray.hpp"
#include <memory>
#include <vector>

struct material;
struct hit_record {
	v4 pt;
	v4 normal;
	double t;
	bool front_face;
	std::shared_ptr<material> material;

	void set_face_normal(const ray &r, const v4 &o_normal);
};

struct hittable {
	virtual bool hit(const ray &r, double t_min, double t_max, hit_record &) const = 0;
};

bool hitlist_hit(const std::vector<std::shared_ptr<hittable>> &, const ray&,double,double,hit_record&);
