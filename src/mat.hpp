#pragma once

#include <cmath>
#include "hittable.hpp"

struct material {
  virtual bool scatter(const ray &, const hit_record &rec, v4 &attenuation,
                       ray &scattered) const = 0;
  virtual ~material() {};
};

struct lambertian : public material {
  lambertian(const v4 &a) : albedo(a) {}
  v4 albedo;

  virtual bool scatter(const ray &r_in, const hit_record &rec, v4 &attenuation,
                       ray &scattered) const override {
    auto scatter_direction = rec.normal + v4_unit(v4_rand_in_unit_sphere());

    if (v4_near_zero(scatter_direction))
      scatter_direction = rec.normal;

    scattered = {rec.pt, scatter_direction};
    attenuation = albedo;
    return true;
  }
};

struct metal : public material {
  v4 albedo;
  float fuzz;
  metal(const v4 &a, float f) : albedo(a), fuzz(f < 1 ? f : 1) {}

  virtual bool scatter(const ray &r_in, const hit_record &rec, v4 &attenuation,
                       ray &scattered) const override {
    const v4 reflected = v4_reflect(v4_unit(r_in.direction), rec.normal);
    scattered = {rec.pt, reflected + fuzz * v4_rand_in_unit_sphere()};
    attenuation = albedo;
    return (v4_dot(scattered.direction, rec.normal) > 0);
  }
};

struct dielectric : public material {
  float ir;
  dielectric(float i) : ir(i) {}

  virtual bool scatter(const ray &r_in, const hit_record &rec,
                       v4 &attenuation, ray &scattered) const override {
    attenuation = (v4){ 1.0, 1.0, 1.0 };
    float refraction_ratio = rec.front_face ? (1.0 / ir) : ir;

    v4 unit_direction = v4_unit(r_in.direction);
	float cos_theta = fmin(v4_dot(-unit_direction, rec.normal), 1.0);
	float sin_theta = sqrt(1.0 - cos_theta*cos_theta);

	bool cannot_refract = refraction_ratio * sin_theta > 1.0;
	v4 direction;

	if (cannot_refract || reflectance(cos_theta, refraction_ratio) > drand48())
		direction = v4_reflect(unit_direction, rec.normal);
	else
	 	direction = v4_refract(unit_direction, rec.normal, refraction_ratio);

    scattered = { rec.pt, direction };
    return true;
  }

  private:
  static float reflectance(float cosine, float ref_index) {
	  auto r0 = (1-ref_index) / (1+ref_index);
	  r0 = r0 * r0;
	  return r0 + (1-r0)*pow((1-cosine), 5); // TODO: ...
  }
};
