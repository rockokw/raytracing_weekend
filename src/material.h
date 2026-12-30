#ifndef MATERIAL_H
#define MATERIAL_H

#include "hittable.h"

class Material {
 public:
  virtual ~Material() = default;

  virtual bool Scatter([[maybe_unused]] const Ray& r_in,
                       [[maybe_unused]] const HitRecord& rec,
                       [[maybe_unused]] Color& attentuation,
                       [[maybe_unused]] Ray& scattered) const {
    return false;
  }
};

class Lambertian : public Material {
 public:
  Lambertian(const Color& albedo) : albedo_(albedo) {}

  bool Scatter([[maybe_unused]] const Ray& r_in, const HitRecord& rec,
               Color& attentuation, Ray& scattered) const override {
    Vec3 scatter_direction = rec.normal + RandomUnitVector();

    // Catch degenerate scatter directions.
    if (scatter_direction.NearZero()) scatter_direction = rec.normal;

    scattered = Ray(rec.p, scatter_direction, r_in.time());
    attentuation = albedo_;
    return true;
  }

 private:
  Color albedo_;
};

class Metal : public Material {
 public:
  Metal(const Color& albedo, double fuzz)
      : albedo_(albedo), fuzz_(fuzz < 1 ? fuzz : 1) {}

  bool Scatter(const Ray& r_in, const HitRecord& rec, Color& attenutation,
               Ray& scattered) const override {
    Vec3 reflected = Reflect(r_in.direction(), rec.normal);
    reflected = UnitVector(reflected) + (fuzz_ * RandomUnitVector());
    scattered = Ray(rec.p, reflected, r_in.time());
    attenutation = albedo_;
    return (Dot(scattered.direction(), rec.normal) > 0);
  }

 private:
  Color albedo_;

  double fuzz_;
};

class Dielectric : public Material {
 public:
  Dielectric(double refraction_index) : refraction_index_(refraction_index) {}

  bool Scatter(const Ray& r_in, const HitRecord& rec, Color& attenuation,
               Ray& scattered) const override {
    attenuation = Color(1.0, 1.0, 1.0);
    double ri = rec.front_face ? (1.0 / refraction_index_) : refraction_index_;

    Vec3 unit_direction = UnitVector(r_in.direction());
    double cos_theta = std::fmin(Dot(-unit_direction, rec.normal), 1.0);
    double sin_theta = std::sqrt(1.0 - cos_theta * cos_theta);

    bool cannot_refract = ri * sin_theta > 1.0;

    Vec3 direction;
    if (cannot_refract || Reflectance(cos_theta, ri) > random_double()) {
      direction = Reflect(unit_direction, rec.normal);
    } else {
      direction = Refract(unit_direction, rec.normal, ri);
    }

    scattered = Ray(rec.p, direction, r_in.time());
    return true;
  }

 private:
  // Refractive index in vaccuum or air, or the ratio of the material's
  // refractive index over the refractive index of the enclosing media
  double refraction_index_;

  static double Reflectance(double cosine, double refraction_index) {
    // Use Schlick's approximation for reflectance.
    double r0 = (1 - refraction_index) / (1 + refraction_index);
    r0 *= r0;
    return r0 + (1 - r0) * std::pow((1 - cosine), 5);
  }
};

#endif
