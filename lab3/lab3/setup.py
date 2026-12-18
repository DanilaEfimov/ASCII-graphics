
#!/usr/bin/env python3

from pathlib import Path
import subprocess
import sys
import os

ROOT = Path.cwd()


def write_file(path: str, content: str):
    target = ROOT / path
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(content.strip() + "\n", encoding="utf-8")
    print(f"[+] Created {path}")


def run(command, check=True):
    print(f"\n$ {' '.join(command)}")
    subprocess.run(command, cwd=ROOT, check=check)


def git_commit(files, message):
    run(["git", "add", *files])
    run(["git", "commit", "-m", message])


def main():
    existing = [p for p in ROOT.iterdir() if p.name != "setup.py"]

    if existing:
        raise SystemExit(
            "Error: directory must be empty except for setup.py."
        )

    print("\n=== OpenGL Laboratory: Variant 1 ===\n")

    # ========================================================
    # 1. Git ignore
    # ========================================================

    write_file(".gitignore", r"""
# Build
/build/
/cmake-build-*/
/CMakeFiles/
/CMakeCache.txt/
/cmake_install.cmake/
/Makefile

# IDE
.idea/
.vscode/
*.user

# Local automation
/auto_commit.sh

# OS
.DS_Store
Thumbs.db
""")

    # ========================================================
    # 2. CMake
    # ========================================================

    write_file("CMakeLists.txt", r"""
cmake_minimum_required(VERSION 3.16)

project(OpenGLLaboratory
    VERSION 1.0
    DESCRIPTION "Circle to diamond OpenGL animation"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)

add_executable(opengl-lab
    src/main.cpp
    src/shape.cpp
    src/color.cpp
)

target_include_directories(opengl-lab PRIVATE src)

target_link_libraries(opengl-lab
    PRIVATE
        OpenGL::GL
        glfw
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(opengl-lab PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()
""")

    # ========================================================
    # 3. Geometry
    # ========================================================

    write_file("src/shape.hpp", r"""
#pragma once

#include <vector>

struct Point {
    float x;
    float y;
};

class Shape {
public:
    explicit Shape(int segments = 256);

    std::vector<Point> generate(float morph) const;

private:
    int segments_;

    Point circlePoint(float angle) const;
    Point diamondPoint(float angle) const;
};
""")

    write_file("src/shape.cpp", r"""
#include "shape.hpp"

#include <cmath>
#include <numbers>

Shape::Shape(int segments)
    : segments_(segments) {}

Point Shape::circlePoint(float angle) const {
    return {
        std::cos(angle),
        std::sin(angle)
    };
}

Point Shape::diamondPoint(float angle) const {
    const float x = std::cos(angle);
    const float y = std::sin(angle);

    const float denominator = std::abs(x) + std::abs(y);

    return {
        x / denominator,
        y / denominator
    };
}

std::vector<Point> Shape::generate(float morph) const {
    std::vector<Point> points;
    points.reserve(segments_);

    for (int i = 0; i < segments_; ++i) {
        const float angle =
            2.0f * std::numbers::pi_v<float> *
            static_cast<float>(i) /
            static_cast<float>(segments_);

        const Point circle = circlePoint(angle);
        const Point diamond = diamondPoint(angle);

        points.push_back({
            circle.x * (1.0f - morph) + diamond.x * morph,
            circle.y * (1.0f - morph) + diamond.y * morph
        });
    }

    return points;
}
""")

    # ========================================================
    # 4. Color
    # ========================================================

    write_file("src/color.hpp", r"""
#pragma once

struct Color {
    float r;
    float g;
    float b;
};

Color hsvToRgb(float hue, float saturation, float value);
""")

    write_file("src/color.cpp", r"""
#include "color.hpp"

#include <algorithm>
#include <cmath>

Color hsvToRgb(float hue, float saturation, float value) {
    hue = std::fmod(hue, 360.0f);

    if (hue < 0.0f) {
        hue += 360.0f;
    }

    const float c = value * saturation;
    const float x = c * (1.0f - std::abs(
        std::fmod(hue / 60.0f, 2.0f) - 1.0f
    ));
    const float m = value - c;

    float r = 0.0f;
    float g = 0.0f;
    float b = 0.0f;

    if (hue < 60.0f) {
        r = c; g = x;
    } else if (hue < 120.0f) {
        r = x; g = c;
    } else if (hue < 180.0f) {
        g = c; b = x;
    } else if (hue < 240.0f) {
        g = x; b = c;
    } else if (hue < 300.0f) {
        r = x; b = c;
    } else {
        r = c; b = x;
    }

    return {
        std::clamp(r + m, 0.0f, 1.0f),
        std::clamp(g + m, 0.0f, 1.0f),
        std::clamp(b + m, 0.0f, 1.0f)
    };
}
""")

    # ========================================================
    # 5. Main application
    # ========================================================

    write_file("src/main.cpp", r"""
#include "color.hpp"
#include "shape.hpp"

#include <GLFW/glfw3.h>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <numbers>

namespace {
    constexpr int WINDOW_WIDTH = 1000;
    constexpr int WINDOW_HEIGHT = 700;

    constexpr float MORPH_PERIOD = 8.0f;
    constexpr float COLOR_PERIOD = 12.0f;

    bool paused = false;
    double pauseStarted = 0.0;
    double pausedDuration = 0.0;

    void keyCallback(
        GLFWwindow* window,
        int key,
        int,
        int action,
        int
    ) {
        if (action != GLFW_PRESS) {
            return;
        }

        if (key == GLFW_KEY_ESCAPE) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }

        if (key == GLFW_KEY_SPACE) {
            const double now = glfwGetTime();

            if (!paused) {
                pauseStarted = now;
                paused = true;
            } else {
                pausedDuration += now - pauseStarted;
                paused = false;
            }
        }

        if (key == GLFW_KEY_R) {
            pausedDuration = glfwGetTime();

            if (paused) {
                pauseStarted = glfwGetTime();
            }
        }
    }

    void configureProjection(int width, int height) {
        glViewport(0, 0, width, height);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();

        const float aspect =
            static_cast<float>(width) /
            static_cast<float>(std::max(height, 1));

        if (aspect >= 1.0f) {
            glOrtho(
                -aspect * 1.2,
                aspect * 1.2,
                -1.2,
                1.2,
                -1.0,
                1.0
            );
        } else {
            glOrtho(
                -1.2,
                1.2,
                -1.2 / aspect,
                1.2 / aspect,
                -1.0,
                1.0
            );
        }

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
    }

    void framebufferCallback(
        GLFWwindow*,
        int width,
        int height
    ) {
        configureProjection(width, height);
    }

    void drawShape(
        const Shape& shape,
        float morph,
        const Color& color
    ) {
        const auto points = shape.generate(morph);

        glColor3f(color.r, color.g, color.b);

        glBegin(GL_TRIANGLE_FAN);

        glVertex2f(0.0f, 0.0f);

        for (const Point& point : points) {
            glVertex2f(
                point.x * 0.8f,
                point.y * 0.8f
            );
        }

        glVertex2f(
            points.front().x * 0.8f,
            points.front().y * 0.8f
        );

        glEnd();
    }
}

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    GLFWwindow* window = glfwCreateWindow(
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        "OpenGL Laboratory — Circle to Diamond",
        nullptr,
        nullptr
    );

    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glfwSetKeyCallback(window, keyCallback);
    glfwSetFramebufferSizeCallback(window, framebufferCallback);

    int width = 0;
    int height = 0;

    glfwGetFramebufferSize(window, &width, &height);
    configureProjection(width, height);

    glClearColor(0.055f, 0.065f, 0.09f, 1.0f);

    Shape shape(256);

    std::cout << "OpenGL Laboratory started.\n";
    std::cout << "SPACE - pause/resume\n";
    std::cout << "R     - restart animation\n";
    std::cout << "ESC   - exit\n";

    while (!glfwWindowShouldClose(window)) {
        const double now = glfwGetTime();

        const double elapsed = paused
            ? pauseStarted - pausedDuration
            : now - pausedDuration;

        const float time = static_cast<float>(elapsed);

        const float morph =
            0.5f * (
                1.0f -
                std::cos(
                    2.0f * std::numbers::pi_v<float> *
                    time / MORPH_PERIOD
                )
            );

        const float hue = std::fmod(
            time * 360.0f / COLOR_PERIOD,
            360.0f
        );

        const Color color = hsvToRgb(
            hue,
            0.78f,
            0.95f
        );

        glClear(GL_COLOR_BUFFER_BIT);
        glLoadIdentity();

        drawShape(shape, morph, color);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
""")

    # ========================================================
    # 6. README
    # ========================================================

    write_file("README.md", r"""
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
""")

    # ========================================================
    # 7. SVG previews
    # ========================================================

    write_file("assets/screenshots/circle.svg", r"""
<svg xmlns="http://www.w3.org/2000/svg" width="800" height="500" viewBox="0 0 800 500">
  <defs>
    <linearGradient id="bg" x2="1" y2="1">
      <stop stop-color="#111827"/>
      <stop offset="1" stop-color="#080d18"/>
    </linearGradient>
    <linearGradient id="shape" x2="1" y2="1">
      <stop stop-color="#42d9ff"/>
      <stop offset="1" stop-color="#8b5cf6"/>
    </linearGradient>
  </defs>
  <rect width="800" height="500" rx="18" fill="url(#bg)"/>
  <circle cx="400" cy="250" r="112" fill="url(#shape)"/>
  <text x="400" y="445" fill="#aab7ca" font-family="sans-serif" font-size="18" text-anchor="middle">CIRCLE STATE · PREVIEW</text>
</svg>
""")

    write_file("assets/screenshots/diamond.svg", r"""
<svg xmlns="http://www.w3.org/2000/svg" width="800" height="500" viewBox="0 0 800 500">
  <defs>
    <linearGradient id="bg" x2="1" y2="1">
      <stop stop-color="#111827"/>
      <stop offset="1" stop-color="#080d18"/>
    </linearGradient>
    <linearGradient id="shape" x2="1" y2="1">
      <stop stop-color="#ffb347"/>
      <stop offset="1" stop-color="#ff4d8d"/>
    </linearGradient>
  </defs>
  <rect width="800" height="500" rx="18" fill="url(#bg)"/>
  <path d="M400 112 L538 250 L400 388 L262 250 Z" fill="url(#shape)"/>
  <text x="400" y="445" fill="#aab7ca" font-family="sans-serif" font-size="18" text-anchor="middle">DIAMOND STATE · PREVIEW</text>
</svg>
""")

    # ========================================================
    # 8. Automatic commit helper
    # ========================================================

    write_file("auto_commit.sh", r"""
#!/usr/bin/env bash
set -euo pipefail

if ! git rev-parse --is-inside-work-tree >/dev/null 2>&1; then
    echo "Error: not inside a Git repository."
    exit 1
fi

if [[ -z "$(git status --porcelain)" ]]; then
    echo "Nothing to commit."
    exit 0
fi

echo "Enter commit message:"
read -r MESSAGE

if [[ ! "$MESSAGE" =~ ^[a-z]+\([a-z0-9_-]+\):[[:space:]].+ ]]; then
    echo "Invalid format."
    echo "Expected: type(scope): message"
    echo "Example: feat(render): improve shape interpolation"
    exit 1
fi

git add -A
git commit -m "$MESSAGE"
""")

    os.chmod(ROOT / "auto_commit.sh", 0o755)

    # ========================================================
    # 9. Git history
    # ========================================================

    print("\n=== Initializing Git ===")

    run(["git", "init", "-b", "main"])

    git_commit(
        [".gitignore", "src/shape.hpp"],
        "chore(project): initialize repository structure"
    )

    git_commit(
        ["CMakeLists.txt"],
        "build(cmake): configure OpenGL and GLFW dependencies"
    )

    git_commit(
        ["src/shape.cpp"],
        "feat(render): implement circle to diamond interpolation"
    )

    git_commit(
        ["src/color.hpp", "src/color.cpp", "src/main.cpp"],
        "feat(animation): add periodic shape and color transitions"
    )

    git_commit(
        ["README.md", "assets/"],
        "docs(readme): add project documentation and previews"
    )

    # Verify that helper script is ignored
    run(["git", "check-ignore", "-q", "auto_commit.sh"])

    # ========================================================
    # 10. Build
    # ========================================================

    print("\n=== Building project ===")

    run(["cmake", "-S", ".", "-B", "build"])
    run(["cmake", "--build", "build", "-j"])

    # ========================================================
    # 11. Summary
    # ========================================================

    print("\n======================================")
    print(" Project created successfully!")
    print("======================================")
    print("\nRun application:")
    print("  ./build/opengl-lab")
    print("\nUse automatic commits:")
    print("  ./auto_commit.sh")
    print("\nGit history:")
    run(["git", "--no-pager", "log", "--oneline"])

    print("\nGit status:")
    run(["git", "status", "--short", "--ignored"])


if __name__ == "__main__":
    main()
