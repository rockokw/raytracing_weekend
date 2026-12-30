#ifndef RAY_H
#define RAY_H

#include "vec3.h"

class Ray {
 public:
  Ray() {}

  Ray(const Point3 &origin, const Vec3 &direction, double time)
      : origin_(origin), direction_(direction), time_(time) {}

  Ray(const Point3 &origin, const Vec3 &direction)
      : Ray(origin, direction, 0) {}

  const Point3 &origin() const { return origin_; }

  const Vec3 &direction() const { return direction_; }

  double time() const { return time_; }

  Point3 At(double t) const { return origin_ + t * direction_; }

 private:
  Point3 origin_;

  Vec3 direction_;

  double time_;
};

#endif
