#pragma once
#include "v4.hpp"

using point3 = v4;
using color  = v4;
using vec3   = v4;

#define point3(x,y,z) (v4){x,y,z,0}
#define color(x,y,z) (v4){x,y,z,0}
#define vec3(x,y,z) (v4){x,y,z,0}
