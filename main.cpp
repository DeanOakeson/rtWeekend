#include "headers/hittable.h"
#include "headers/hittableList.h"
#include "headers/rtweekend.h"
#include "headers/sphere.h"
#include <fstream>

auto lerp(double startVal, double endVal, double a) {
  auto blendedVal = (1 - a) * startVal + (a * endVal);
  return blendedVal;
}

color ray_color(const ray &r, const hittable &world) {

  hit_record rec;
  if (world.hit(r, 0, infinity, rec)) {
    return 0.5 * (rec.normal + color(1, 1, 1));
  }

  // BACKGROUND
  vec3 unit_direction = unit_vector(r.direction());
  auto ay = 0.5 * (unit_direction.y() + 1.0);
  auto ax = 0.5 * (unit_direction.x() + 1.0);
  return (1.0 - ay) * color(lerp(0.0, 1.0, ax), 0.0, 1.0) +
         ay * color(0.5, 0.0, lerp(0.0, 1.0, ay));

  return color(r.direction());
}

int main() {
  // IMAGE
  auto aspectRatio = 4 / 3;
  int image_width = 1000;

  // CALCULATE IMAGE HEIGHT
  int image_height = int(image_width / aspectRatio);
  image_height = (image_height < 1) ? 1 : image_height;

  // WORLD & SPHERE
  auto sCenter = point3(0, 0, -1);
  double sRadius = 0.50;

  hittable_list world;
  world.add(make_shared<sphere>(sCenter, sRadius));
  world.add(make_shared<sphere>(point3(0, -100.5, -1), 100));

  // CAMERA CREATION

  auto focal_length = 1.0;
  auto viewport_height = 2.0;
  auto viewport_width = viewport_height * (double(image_width) / image_height);
  auto camera_center = point3(0, 0, 0);

  // Calculate the vectors across the hori and vert viewport edges
  auto viewport_u = vec3(viewport_width, 0, 0);
  auto viewport_v = vec3(0, -viewport_height, 0);

  // Calulate the hori and vert delta vectors from pixel to pixel
  auto pixel_delta_u = viewport_u / image_width;
  auto pixel_delta_v = viewport_v / image_height;

  // Calculate the location of the upper left pixel
  auto viewport_upper_left = camera_center - vec3(0, 0, focal_length) -
                             viewport_u / 2 - viewport_v / 2;
  auto pixel00_loc =
      viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

  // OPEN IMAGE
  std::ofstream outFile;
  outFile.open("image.ppm");

  if (!outFile) {
    std::cerr << "error: file not opened\n";
    return 1;
  }

  // RENDER
  outFile << "P3\n" << image_width << ' ' << image_height << "\n255\n";

  for (int j = 0; j < image_height; j++) {
    std::clog << "\rScanlines remaining: " << (image_height - j) << ' '
              << std::flush;
    for (int i = 0; i < image_width; i++) {
      auto pixel_center =
          pixel00_loc + (i * pixel_delta_u) + (j * pixel_delta_v);
      auto ray_direction = pixel_center - camera_center;
      ray r(camera_center, ray_direction);

      color pixel_color = ray_color(r, world);
      write_color(outFile, pixel_color);
    }
  }
  std::clog << "\rDone ";
}
