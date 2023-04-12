#pragma once


typedef double v4 __attribute__ ((vector_size (4*sizeof(double))));

double v4_magnitude(const v4 &);
double v4_magnitude_sq(const v4 &);
double v4_dot(const v4 &, const v4 &);

bool v4_near_zero(const v4 &);

v4 v4_refract(const v4 &, const v4 &, double);
v4 v4_reflect(const v4 &, const v4 &);
v4 v4_cross(const v4 &, const v4 &);
v4 v4_unit(const v4 &);
v4 v4_rand();
v4 v4_rand(double min, double max);
v4 v4_rand_in_unit_sphere();
