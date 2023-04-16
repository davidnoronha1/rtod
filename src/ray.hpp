#pragma once
#include "v4.hpp"

struct ray {
	v4 origin;
	v4 direction;

	v4 at(float t) const {
		return origin + t*direction;
	}
};
