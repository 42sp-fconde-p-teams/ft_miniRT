*This project has been created as part of the 42 curriculum by fconde-p and thfernan.*

# ft_miniRT

> _FT stands for Filipe and Thaís. ;)_

## Description

**miniRT** is a ray tracing project from the 42 curriculum.

The goal is to render 3D scenes described by a `.rt` scene file using the miniLibX graphic library, entirely in C. The renderer casts rays from the camera through a virtual viewport and computes intersections with geometric objects. Lighting, shadows, reflections, and refractions are then applied to produce the final image.

This project focuses on:
* Ray tracing and vector/matrix mathematics
* Geometric intersection tests
* Lighting and material behavior
* Scene parsing and validation
* Memory management in C
* Working with a graphic library (miniLibX)

---

## Core Concepts

* **Primary rays** — Cast from the camera position through each virtual screen pixel into the scene.
* **Secondary rays** — Cast from hit points toward lights (shadow rays), reflected directions (reflection rays), and refracted directions (refraction rays).
* **Ray equation** — $P(t) = O + tD$, where $O$ is the ray origin, $D$ is the normalized direction, and $t$ is the distance along the ray.
* **Intersections** — Ray-plane, ray-sphere, ray-cylinder, and other geometric intersection tests.
* **Lighting** — Ambient, diffuse, and specular components, including shadow computation.
* **Camera and viewport** — Conversion of screen pixels into world-space rays.

---

## Instructions

### Compilation

To compile the mandatory part:
```bash
make
```

This will generate the executable:
```bash
./miniRT
```

To clean object files:
```bash
make clean
```

To remove all binaries and objects:
```bash
make fclean
```

To recompile everything:
```bash
make re
```

### Usage

```bash
./miniRT scenes/example.rt
```

The program reads the scene file, validates its contents, builds the scene, and opens a miniLibX window with the rendered image.

Example scene elements usually include:
* Ambient light
* Camera
* Light(s)
* Geometric objects such as spheres, planes, and cylinders

Invalid scene files, malformed identifiers, missing mandatory elements, and invalid numeric values are handled with proper error messages.

---

## Resources

### Algorithm and Project References
* **42 Subject PDF** — miniRT
* **Repo miniLibX** — Source code and internal documentation.
* **External documentation miniLibX** — External documentation.
* **Raytracing from scratch: no libraries, just math**, by Dr. Pavel Vlašánek — Core concepts about raytracing focusing on math instead of code.

### AI Usage
AI tools were used during the development of this project to:
* Assist with debugging runtime errors and memory issues
* Help structure and validate the Makefile
* Organization of this README

*All algorithmic decisions, implementations, and final code were written and validated by the authors.*

---

## Notes
* The project follows the Norm of 42.
* Error handling is implemented for invalid scene files, malformed input, and invalid numeric values.
* Memory management is handled carefully: allocated resources are freed and leaks are avoided.
* The renderer uses miniLibX for window management and image display.