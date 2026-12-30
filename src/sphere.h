#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"
#include "rtweekend.h"

class Sphere : public Hittable {
 public:
  // Stationary Sphere
  Sphere(const Point3& static_center, double radius, shared_ptr<Material> mat)
      : center_(static_center, Vec3(0, 0, 0)),
        radius_(std::fmax(0, radius)),
        material_(mat) {}

  // Moving Sphere
  Sphere(const Point3& center1, const Point3& center2, double radius,
         shared_ptr<Material> mat)
      : center_(center1, center2 - center1),
        radius_(std::fmax(0, radius)),
        material_(mat) {}

  bool Hit(const Ray& r, Interval ray_t, HitRecord& rec) const override {
    Point3 current_center = center_.At(r.time());
    Vec3 oc = current_center - r.origin();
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
    Vec3 outward_normal = (rec.p - current_center) / radius_;
    rec.SetFaceNormal(r, outward_normal);
    rec.mat = material_;

    return true;
  }

 private:
  Ray center_;

  double radius_;

  shared_ptr<Material> material_;
};

#endif
