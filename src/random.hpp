#pragma once
#include <cstdlib>

double random_double(double min, double max) {
	return min + (max-min)*drand48();
}
