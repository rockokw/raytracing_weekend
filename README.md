# Raytracing Weekend
A basic path tracer based on the [Ray Tracing in One Weekend](https://raytracing.github.io/) book series.

![Initial image](./images/book1/00_hello.png)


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

### In One Weekend

|  |  |
|:--:|:--:|
![First rays](./images/book1/01_first_rays.png) | ![Hit sphere](./images/book1/02_hit_sphere.png)
First rays | Hitting a sphere

|  |  |
|:--:|:--:|
![Sphere normals](./images/book1/03_sphere_normals.png) | ![Two spheres](./images/book1/04_two_spheres.png)
Sphere normals | Two spheres

|  |  |
|:--:|:--:|
![Anti-aliasing](./images/book1/05_antialiasing.png) | ![Diffuse materials](./images/book1/06_diffuse_materials.png)
Anti-aliasing | Diffuse materials

|  |  |
|:--:|:--:|
![Shiny metal](./images/book1/07a_shiny_metal.png) | ![Fuzzy metal](./images/book1/07b_fuzzy_metal.png)
Shiny metal | Fuzzy metal

|  |  |
|:--:|:--:|
![Dielectric material](./images/book1/08_dielectric.png) | ![Alternate viewpoint](./images/book1/09_camera.png)
Dielectric material | Alternate viewpoint

|  |  |
|:--:|:--:|
![Defocus blur (depth of field)](./images/book1/10_defocus_blur.png) | ![Setting the stage](./images/book1/11_finale_large_spheres.png)
Defocus blur (depth of field) | Setting the stage

|  |
|:--:|
![Final scene](./images/book1/12_finale.png)
Final scene

### In One Week

|  |
|:--:|
![Motion blur](./images/book2/01_motion_blur.png)
Motion blur
