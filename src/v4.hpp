#pragma once
#include <immintrin.h>

typedef float v4 __attribute__ ((vector_size (4*sizeof(float))));

void v4_init_rand_cache();
float v4_magnitude(const v4 );
float v4_magnitude_sq(const v4 );
float v4_dot(const v4 , const v4 );

bool v4_near_zero(const v4 );

float drand48_from_cache();


#define v4_dot_macro(a,b) _mm_cvtss_f32(_mm_dp_ps(a, b, 0x71)) 
v4 v4_refract(const v4 , const v4 , float);
v4 v4_reflect(const v4 , const v4 );
v4 v4_cross(const v4 , const v4 );
v4 v4_unit(const v4 );
v4 v4_rand();
v4 v4_rand(float min, float max);
v4 v4_rand_in_unit_sphere();
v4 v4_rand_in_unit_disk();
