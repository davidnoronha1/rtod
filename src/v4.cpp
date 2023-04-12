#include "v4.hpp"
#include "random.hpp"
#include <algorithm>
#include <cmath>

double v4_magnitude_sq(const v4 &i) {
	return v4_dot(i,i);
}

double v4_magnitude(const v4 &i) {
	return sqrt(v4_magnitude_sq(i));
}

double v4_dot(const v4 &a, const v4 &b) {
	const v4 t = a*b;
	return t[0]+t[1]+t[2];
}

v4 v4_rand_in_unit_sphere() {
	while (true) {
		auto p = v4_rand(-1,1);
		if (v4_magnitude_sq(p) >= 1)
			continue;
		return p;
	}
}

v4 v4_rand() {
	return {drand48(),drand48(),drand48(),0};
}

v4 v4_rand(double min, double max) {
	return {random_double(min, max), random_double(min, max), random_double(min, max), 0 };
}

v4 v4_cross(const v4 &a, const v4 &b) {
	return {
		a[1]*b[2] - a[2]*b[1],
		a[2]*b[0] - a[0]*b[2],
		a[0]*b[1] - a[1]*b[0],
		0
	};
}

v4 v4_refract(const v4 &uv, const v4 &n, double s) {
	auto cos_theta = std::min(v4_dot(-uv, n), 1.0);
	v4 r_out_perp = s * (uv + cos_theta*n);
	v4 r_out_para = -sqrt(fabs(1.0 - v4_magnitude_sq(r_out_perp))) * n;
	return r_out_perp + r_out_para;
}

v4 v4_reflect(const v4 &v, const v4 &n) {
	return v - 2.0*v4_dot(v, n)*n;
}

// TODO: check the comparison
bool v4_near_zero(const v4 &in) {
	const auto sigma = 1e-8;
	const v4 abs_in = in > -in ? in : -in;
	return abs_in[0] < sigma && abs_in[1] < sigma && abs_in[1] < sigma;
}

v4 v4_unit(const v4 &i) {
	return i / v4_magnitude(i);
}
