#ifndef RTWEEKEND_H
#define RTWEEKEND_H

#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <random>

/* std typedefs */
using std::make_shared;
using std::shared_ptr;

/* Constants */
const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;
const int seed = 1337;

/* Utility Functions */
inline double DegreesToRadians(double degrees) { return degrees * pi / 180.0; }

inline double random_double() {
  // Returns a random real in [0, 1).
  static std::uniform_real_distribution<double> distribution(0.0, 1.0);
  static std::mt19937 generator(seed);
  return distribution(generator);
}

inline double random_double(double min, double max) {
  // Returns a random real in [min, max).
  return min + (max - min) * random_double();
}

// Common Headers
#include "color.h"
#include "interval.h"
#include "ray.h"
#include "vec3.h"

#endif
