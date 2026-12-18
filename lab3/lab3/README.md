# OpenGL Laboratory — Variant 1

<p align="center">
  <strong>Circle ↔ Diamond</strong><br>
  Smooth geometric transformation with periodic color animation
</p>

<p align="center">
  <img src="assets/screenshots/circle.svg" width="48%" alt="Circle preview">
  <img src="assets/screenshots/diamond.svg" width="48%" alt="Diamond preview">
</p>

## Overview

This project implements the first variant of the OpenGL laboratory assignment.

The application displays a shape that smoothly transforms from a circle into a
diamond and back. Its color changes continuously over time.

## Features

- Smooth interpolation between a circle and a diamond.
- Periodic color transitions using the HSV color model.
- Configurable animation periods.
- Pause, resume and restart controls.
- CMake-based build configuration.
- C++17 implementation.

## Technologies

- C++17
- OpenGL
- GLFW
- CMake

## Build

### Dependencies

On Arch Linux:

```bash
sudo pacman -S --needed base-devel cmake glfw mesa
```

### Compile

```bash
cmake -S . -B build
cmake --build build
```

### Run

```bash
./build/opengl-lab
```

## Controls

| Key | Action |
|---|---|
| `SPACE` | Pause / resume animation |
| `R` | Restart animation |
| `ESC` | Exit application |

## Implementation

### Geometric transformation

The shape is represented by points distributed along its boundary.

For each angle, two points are calculated:

- A point on the unit circle.
- A point on the unit diamond.

The resulting point is obtained by linear interpolation:

\[
P(t) = (1-t)P_{\text{circle}} + tP_{\text{diamond}},
\]

where \(t\) changes periodically between 0 and 1.

### Color animation

The color is calculated in the HSV color space. The hue component changes
periodically, producing a continuous color transition.

## Project structure

```text
.
├── assets/
│   └── screenshots/
│       ├── circle.svg
│       └── diamond.svg
├── src/
│   ├── color.cpp
│   ├── color.hpp
│   ├── main.cpp
│   ├── shape.cpp
│   └── shape.hpp
├── .gitignore
├── CMakeLists.txt
└── README.md
```

---

<p align="center">
  <sub>OpenGL Laboratory · Variant 1</sub>
</p>
