#ifndef VEC3_H
#define VEC3_H

#include "rtweekend.h"

class Vec3 {
 public:
  double e[3];

  Vec3() : e{0, 0, 0} {}

  Vec3(double e0, double e1, double e2) : e{e0, e1, e2} {}

  double x() const { return e[0]; }
  double y() const { return e[1]; }
  double z() const { return e[2]; }

  Vec3 operator-() const { return Vec3{-e[0], -e[1], -e[2]}; }
  double operator[](int i) const { return e[i]; }
  double &operator[](int i) { return e[i]; }

  Vec3 &operator+=(const Vec3 &v) {
    e[0] += v.e[0];
    e[1] += v.e[1];
    e[2] += v.e[2];
    return *this;
  }

  Vec3 &operator*=(double t) {
    e[0] *= t;
    e[1] *= t;
    e[2] *= t;
    return *this;
  }

  Vec3 &operator/=(double t) { return *this *= 1 / t; }

  double Length() const { return std::sqrt(LengthSquared()); }

  double LengthSquared() const {
    return e[0] * e[0] + e[1] * e[1] + e[2] * e[2];
  }

  bool NearZero() const {
    // Returns true if the vector is close to zero in all dimensions.
    double s = 1e-8;
    return (std::fabs(e[0]) < s) && (std::fabs(e[1]) < s) &&
           (std::fabs(e[2]) < s);
  }

  static Vec3 Random() {
    return Vec3(random_double(), random_double(), random_double());
  }

  static Vec3 Random(double min, double max) {
    return Vec3(random_double(min, max), random_double(min, max),
                random_double(min, max));
  }
};

using Point3 = Vec3;

/* Vector Utility Functions */

inline std::ostream &operator<<(std::ostream &out, const Vec3 &v) {
  return out << v.e[0] << ' ' << v.e[1] << ' ' << v.e[2];
}

inline Vec3 operator+(const Vec3 &u, const Vec3 &v) {
  return Vec3(u.e[0] + v.e[0], u.e[1] + v.e[1], u.e[2] + v.e[2]);
}

inline Vec3 operator-(const Vec3 &u, const Vec3 &v) {
  return Vec3(u.e[0] - v.e[0], u.e[1] - v.e[1], u.e[2] - v.e[2]);
}

inline Vec3 operator*(const Vec3 &u, const Vec3 &v) {
  return Vec3(u.e[0] * v.e[0], u.e[1] * v.e[1], u.e[2] * v.e[2]);
}

inline Vec3 operator*(double t, const Vec3 &u) {
  return Vec3(t * u.e[0], t * u.e[1], t * u.e[2]);
}

inline Vec3 operator*(const Vec3 &u, double t) { return t * u; }

inline Vec3 operator/(const Vec3 &u, double t) { return (1 / t) * u; }

inline double Dot(const Vec3 &u, const Vec3 &v) {
  return u.e[0] * v.e[0] + u.e[1] * v.e[1] + u.e[2] * v.e[2];
}

inline Vec3 Cross(const Vec3 &u, const Vec3 &v) {
  return Vec3(u.e[1] * v.e[2] - u.e[2] * v.e[1],
              u.e[2] * v.e[0] - u.e[0] * v.e[2],
              u.e[0] * v.e[1] - u.e[1] * v.e[0]);
}

inline Vec3 UnitVector(const Vec3 &u) { return u / u.Length(); }

inline Vec3 RandomInUnitDisk() {
  // Generate a random point in a unit disk using rejection sampling.
  while (true) {
    Vec3 p = Vec3(random_double(-1, 1), random_double(-1, 1), 0);
    if (p.LengthSquared() < 1) {
      return p;
    }
  }
}

inline Vec3 RandomUnitVector() {
  // Generate a unit vector using rejection sampling.
  while (true) {
    Vec3 p = Vec3::Random(-1, 1);
    double len_sq = p.LengthSquared();
    if (1e-160 < len_sq && len_sq <= 1) {
      return p / sqrt(len_sq);
    }
  }
}

inline Vec3 RandomOnHemisphere(const Vec3 &normal) {
  Vec3 on_unit_sphere = RandomUnitVector();
  if (Dot(on_unit_sphere, normal) > 0.0) {
    // In the same hemisphere as the normal.
    return on_unit_sphere;
  } else {
    return -on_unit_sphere;
  }
}

inline Vec3 Reflect(const Vec3 &v, const Vec3 &n) {
  return v - 2 * Dot(v, n) * n;
}

inline Vec3 Refract(const Vec3 &uv, const Vec3 &n, double eta_i_over_eta_t) {
  double cos_theta = std::fmin(Dot(-uv, n), 1.0);
  Vec3 r_out_perp = eta_i_over_eta_t * (uv + cos_theta * n);
  Vec3 r_out_parallel =
      -std::sqrt(std::fabs(1.0 - r_out_perp.LengthSquared())) * n;
  return r_out_perp + r_out_parallel;
}

#endif
