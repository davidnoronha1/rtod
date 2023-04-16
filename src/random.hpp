#pragma once
#include <cstdlib>
#include "v4.hpp"

float random_float(float min, float max) {
	return min + (max-min)*drand48();
}
