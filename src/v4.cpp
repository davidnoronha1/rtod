#include "v4.hpp"
#include <algorithm>
#include <cmath>
#include <array>
#include <climits>

static __attribute__((always_inline)) __m128 abs_ps(__m128 x) {
    const __m128 sign_mask = _mm_set1_ps(-0.f); // -0.f = 1 << 31
    return _mm_andnot_ps(sign_mask, x);
}

float random_float(const float min, const float max)  {
    return min + (max-min)*drand48();
}


v4 v4_rand() {
	return (v4){(float)drand48(),(float)drand48(),(float)drand48(),0};
}

v4 v4_rand(float min, float max) {
	return (v4){random_float(min, max), random_float(min, max), random_float(min, max), 0 };
}

__attribute__((always_inline)) float v4_dot(const v4 a, const v4 b) {
    return _mm_cvtss_f32(_mm_dp_ps(a, b, 0x71));
}


float v4_magnitude_sq(const v4 i) {
	return v4_dot(i,i);
}

// Clang optimizes this correctly
float v4_magnitude(const v4 i) {
	return _mm_cvtss_f32(_mm_sqrt_ss(_mm_dp_ps(i, i, 0x71)));
}

std::array<v4, 256> v4_rand_in_unit_sphere_cache;

v4 v4_rand_in_unit_sphere() {
	static thread_local unsigned char tick = 0;
	return v4_rand_in_unit_sphere_cache[tick++];
}

static v4 v4_rand_in_unit_sphere_gen() {
	while (true) {
		auto p = v4_rand(-1,1);
		if (v4_magnitude_sq(p) >= 1)
			continue;
		return p;
	}
}

std::array<v4,         256> v4_rand_in_unit_disk_cache;
std::array<float, SHRT_MAX> drand48_cache;

v4 v4_rand_in_unit_disk() {
	static thread_local unsigned char tick = 0;
	return v4_rand_in_unit_disk_cache[tick++];
}

static v4 v4_rand_in_unit_disk_gen() {
	while (true) {
		const v4 p = {random_float(-1, +1), random_float(-1, +1), 0, 0};
		if (v4_magnitude_sq(p) >= 1)
			continue;
		return p;
	}
}

float drand48_from_cache() {
	static thread_local unsigned char tick = 0;
	return drand48_cache[tick++];
}

void v4_init_rand_cache() {
	for (auto &v : v4_rand_in_unit_sphere_cache)
		v = v4_rand_in_unit_sphere_gen();
	for (auto &v : v4_rand_in_unit_disk_cache)
		v = v4_rand_in_unit_disk_gen();
	for (auto &v : drand48_cache)
		v = drand48();
}

v4 v4_cross( v4 vec0, v4 vec1 ) {
    __m128 tmp0 = _mm_shuffle_ps(vec0,vec0,_MM_SHUFFLE(3,0,2,1));
    __m128 tmp1 = _mm_shuffle_ps(vec1,vec1,_MM_SHUFFLE(3,1,0,2));
    __m128 tmp2 = _mm_mul_ps(tmp0,vec1);
    __m128 tmp3 = _mm_mul_ps(tmp0,tmp1);
    __m128 tmp4 = _mm_shuffle_ps(tmp2,tmp2,_MM_SHUFFLE(3,0,2,1));
    return _mm_sub_ps(tmp3,tmp4);
}

// not used anywhere so not optimized
v4 v4_refract(const v4 uv, const v4 n, float s) {
	auto cos_theta = std::min(v4_dot(-uv, n), (float)1.0);
	v4 r_out_perp = s * (uv + cos_theta*n);
	v4 r_out_para = -std::sqrt(std::abs((float)(1.0 - v4_magnitude_sq(r_out_perp)))) * n;
	return r_out_perp + r_out_para;
}

v4 v4_reflect(const v4 v, const v4 n) {
	return v - (float)2.0*v4_dot(v, n)*n;
}

bool v4_near_zero(const v4 in) {
	const v4 t = {1e-8,1e-8,1e-8,0};
	const v4 cmp = _mm_cmplt_ps(abs_ps(t),in);
	return _mm_testz_si128((__m128i)cmp, (__m128i)cmp);
}

v4 v4_unit(const v4 i) {
	const v4 tmp = _mm_rsqrt_ss(_mm_dp_ps(i, i, 0x71));
    return i * _mm_shuffle_ps(tmp, tmp, 0);
}

