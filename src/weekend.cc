#include "camera.h"
#include "hittable.h"
#include "hittable_list.h"
#include "rtweekend.h"
#include "sphere.h"

int main() {
  /* World */
  HittableList world;

  auto ground_material = make_shared<Lambertian>(Color(0.5, 0.5, 0.5));
  world.Add(make_shared<Sphere>(Point3(0, -1000, 0), 1000, ground_material));

  for (int a = -11; a < 11; ++a) {
    for (int b = -11; b < 11; ++b) {
      const double jitter = 0.9;
      Point3 center(a + jitter * random_double(), 0.2,
                    b + jitter * random_double());

      if ((center - Point3(4, 0.2, 0)).Length() > 0.9) {
        shared_ptr<Material> sphere_material;

        double material_selection = random_double();
        if (material_selection < 0.8) {
          // Diffuse
          Color albedo = Color::Random() * Color::Random();
          sphere_material = make_shared<Lambertian>(albedo);
          Point3 center2 = center + Vec3(0, random_double(0, 0.5), 0);
          world.Add(make_shared<Sphere>(center, center2, 0.2, sphere_material));
        } else if (material_selection < 0.95) {
          // Metal
          Color albedo = Color::Random(0.5, 1);
          double fuzz = random_double(0, 0.5);
          sphere_material = make_shared<Metal>(albedo, fuzz);
          world.Add(make_shared<Sphere>(center, 0.2, sphere_material));
        } else {
          // Glass
          sphere_material = make_shared<Dielectric>(1.5);
          world.Add(make_shared<Sphere>(center, 0.2, sphere_material));
        }
      }
    }
  }

  auto material1 = make_shared<Dielectric>(1.5);
  world.Add(make_shared<Sphere>(Point3(0, 1, 0), 1.0, material1));

  auto material2 = make_shared<Lambertian>(Color(0.4, 0.2, 0.1));
  world.Add(make_shared<Sphere>(Point3(-4, 1, 0), 1.0, material2));

  auto material3 = make_shared<Metal>(Color(0.7, 0.6, 0.5), 0.0);
  world.Add(make_shared<Sphere>(Point3(4, 1, 0), 1.0, material3));

  /* Camera */
  Camera cam;
  cam.aspect_ratio = 16.0 / 9.0;
  cam.image_width = 400;
  cam.samples_per_pixel = 100;
  cam.max_ray_depth = 50;

  cam.vfov = 20;
  cam.look_from = Point3(13, 2, 3);
  cam.look_at = Point3(0, 0, 0);
  cam.v_up = Vec3(0, 1, 0);

  cam.defocus_angle = 0.6;
  cam.focus_distance = 10.0;

  cam.Render(world);

  return 0;
}
