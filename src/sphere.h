#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"
#include "rtweekend.h"

class Sphere : public Hittable {
 public:
  Sphere(const Point3& center, double radius, shared_ptr<Material> mat)
      : center_(center), radius_(std::fmax(0, radius)), mat_(mat) {}

  bool Hit(const Ray& r, Interval ray_t, HitRecord& rec) const override {
    Vec3 oc = center_ - r.origin();
    double a = r.direction().LengthSquared();
    double h = Dot(r.direction(), oc);
    double c = oc.LengthSquared() - radius_ * radius_;

    double discriminant = (h * h) - (a * c);
    if (discriminant < 0) {
      return false;
    }

    double sqrtd = std::sqrt(discriminant);

    // Find nearest root that lies in the acceptable range of t.
    double root = (h - sqrtd) / a;
    if (!ray_t.Surrounds(root)) {
      root = (h + sqrtd) / a;
      if (!ray_t.Surrounds(root)) {
        return false;
      }
    }

    rec.t = root;
    rec.p = r.At(rec.t);
    rec.normal = (rec.p - center_) / radius_;
    Vec3 outward_normal = (rec.p - center_) / radius_;
    rec.SetFaceNormal(r, outward_normal);
    rec.mat = mat_;

    return true;
  }

 private:
  Point3 center_;

  double radius_;

  shared_ptr<Material> mat_;
};

#endif
