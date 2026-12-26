#ifndef CAMERA_H
#define CAMERA_H

#include "hittable.h"
#include "material.h"

using std::max;

class Camera {
 public:
  double aspect_ratio = 1.0;  // Ratio of image width over height

  int image_width = 100;  // Rendered image width in pixel count

  int samples_per_pixel = 10;  // Num of random samples to take for each pixel

  int max_ray_depth = 10;  // Maximum number of ray bounces into scene

  double vfov = 90;  // Vertical view angle (field of view), in degrees

  Point3 look_from = Point3(0, 0, 0);  // Point camera is looking from

  Point3 look_at = Point3(0, 0, -1);  // Point camera is looking at

  Vec3 v_up = Vec3(0, 1, 0);  // Camera-relative up direction

  void Render(const Hittable& world) {
    Initialize();

    std::cout << "P3\n" << image_width << ' ' << image_height_ << "\n255\n";

    for (int row = 0; row < image_height_; ++row) {
      std::clog << "\rScanlines remaining: " << (image_height_ - row) << ' '
                << std::flush;

      for (int col = 0; col < image_width; ++col) {
        Color pixel_color(0, 0, 0);
        for (int sample = 0; sample < samples_per_pixel; ++sample) {
          Ray r = GetRay(col, row);
          pixel_color += RayColor(r, max_ray_depth, world);
        }

        WriteColor(std::cout, pixel_samples_scale_ * pixel_color);
      }
    }
    std::clog << "\rDone.                 \n";
  }

 private:
  int image_height_;  // Rendered image height in pixel count

  double pixel_samples_scale_;  // Color scale factor for a sum of pixel samples

  Point3 center_;  // Camera center

  Point3 pixel00_loc_;  // Location of pixel 0, 0

  Vec3 pixel_delta_u_;  // Offset of pixel to the right

  Vec3 pixel_delta_v_;  // Offset of pixel below

  Vec3 u_, v_, w_;  // Camera frame basis vectors

  void Initialize() {
    // Determine image height based on aspect ratio, with a min of 1.
    image_height_ = max(1, static_cast<int>(image_width / aspect_ratio));

    pixel_samples_scale_ = 1.0 / samples_per_pixel;

    center_ = look_from;

    // Viewport dimensions
    auto focal_length = (look_from - look_at).Length();
    auto theta = DegreesToRadians(vfov);
    auto h = std::tan(theta / 2);
    auto viewport_height = 2 * h * focal_length;
    auto viewport_width =
        viewport_height * (static_cast<double>(image_width) / image_height_);

    // Calculate the basis vectors for the camera coordinate frame.
    w_ = UnitVector(look_from - look_at);
    u_ = UnitVector(Cross(v_up, w_));
    v_ = Cross(w_, u_);

    // Calculate horizontal and vertical viewport vectors.
    auto viewport_u = viewport_width * u_;    // Vector across horizontal edge
    auto viewport_v = viewport_height * -v_;  // Vector across vertical edge

    pixel_delta_u_ = viewport_u / image_width;
    pixel_delta_v_ = viewport_v / image_height_;

    // Calculate viewport coordinates.
    auto viewport_upper_left =
        center_ - (focal_length * w_) - viewport_u / 2 - viewport_v / 2;
    pixel00_loc_ = viewport_upper_left;
  }

  Vec3 SampleSquare() const {
    // Returns the vector to a random point in the [-0.5, -0.5] - [0.5, 0.5]
    // unit square.
    return Vec3(random_double() - 0.5, random_double() - 0.5, 0);
  }

  Ray GetRay(int col, int row) const {
    // Construct a camera ray originating from the origin (camera center) and
    // directed at a randomly sampled point around the pixel location col, row.
    auto offset = SampleSquare();
    auto pixel_sample = pixel00_loc_ + ((col + offset.x()) * pixel_delta_u_) +
                        ((row + offset.y()) * pixel_delta_v_);

    auto ray_origin = center_;
    auto ray_direction = pixel_sample - ray_origin;
    return Ray(ray_origin, ray_direction);
  }

  Color RayColor(const Ray& r, const int depth, const Hittable& world) const {
    // No more light is gathered if the ray depth (bounce limit) is exceeded.
    // This prevents boundless recursion.
    if (depth <= 0) return Color(0, 0, 0);

    HitRecord rec;
    if (world.Hit(r, Interval(0.001, infinity), rec)) {
      Ray scattered;
      Color attenuation;
      if (rec.mat->Scatter(r, rec, attenuation, scattered)) {
        return attenuation * RayColor(scattered, depth - 1, world);
      }
      return Color(0, 0, 0);
    }

    Vec3 unit_direction = UnitVector(r.direction());
    auto a = 0.5 * (unit_direction.y() + 1.0);

    const Color kWhite{1.0, 1.0, 1.0};
    const Color kBlue{0.5, 0.7, 1.0};
    return (1 - a) * kWhite + a * kBlue;
  }
};

#endif
