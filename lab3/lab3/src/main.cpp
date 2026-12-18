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
