# Raytracing Weekend
A basic path tracer based on the [Ray Tracing in One Weekend](https://raytracing.github.io/) book.

![Initial image](./images/00_hello.png)


## About

Compared to the guide, I made some modifications to accommodate personal goals as described below:

- While the authors opted for a C-style approach in their coding, I adopted the [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html) to help fully embrace the language and its modern usage.


## Getting Started

#### Requirements

- clang (tested with 18.1.8)

#### Execution

```bash
make && make run > hello.ppm
```

The [PPM](https://en.wikipedia.org/wiki/Netpbm) (portable pixmap format) file can be opened in common image viewers.

## Imagery

Here are some of the images produced while developing this path tracer.


<!-- |  |  |
|:--:|:--:|
![First rays](./images/01_first_rays.png) First rays | ![Hit sphere](./images/02_hit_sphere.png) Hitting a sphere
![Sphere normals](./images/03_sphere_normals.png) Sphere normals | ![Two spheres](./images/04_two_spheres.png) Two spheres
![Anti-aliasing](./images/05_antialiasing.png) Anti-aliasing | ![Diffuse materials](./images/06_diffuse_materials.png) Diffuse materials -->

|  |  |
|:--:|:--:|
![First rays](./images/01_first_rays.png) | ![Hit sphere](./images/02_hit_sphere.png)
First rays | Hitting a sphere

|  |  |
|:--:|:--:|
![Sphere normals](./images/03_sphere_normals.png) | ![Two spheres](./images/04_two_spheres.png)
Sphere normals | Two spheres

|  |  |
|:--:|:--:|
![Anti-aliasing](./images/05_antialiasing.png) | ![Diffuse materials](./images/06_diffuse_materials.png)
Anti-aliasing | Diffuse materials

|  |  |
|:--:|:--:|
![Shiny metal](./images/07a_shiny_metal.png) | ![Fuzzy metal](./images/07b_fuzzy_metal.png)
Shiny metal | Fuzzy metal

|  |  |
|:--:|:--:|
![Dielectric material](./images/08_dielectric.png) | ![Alternate viewpoint](./images/09_camera.png)
Dielectric material | Alternate viewpoint

|  |  |
|:--:|:--:|
![Defocus blur (depth of field)](./images/10_defocus_blur.png) | ![Setting the stage](./images/11_finale_large_spheres.png)
Defocus blur (depth of field) | Setting the stage

|  |
|:--:|
![Final scene](./images/12_finale.png)
Final scene
