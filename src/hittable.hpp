#pragma once
#include "v4.hpp"
#include "ray.hpp"
#include <memory>
#include <vector>


struct material;
struct hit_record {
	v4 pt;
	v4 normal;
	float t;
	bool front_face;
	material* mat_ptr;

	void set_face_normal(const ray &r, const v4 &o_normal);
};

struct hittable {
	virtual bool hit(const ray r, const float t_min, const float t_max, hit_record&) const noexcept = 0;
	virtual ~hittable() {};
};

bool hitlist_hit(size_t,hittable**, const ray&, float,float,hit_record&);
