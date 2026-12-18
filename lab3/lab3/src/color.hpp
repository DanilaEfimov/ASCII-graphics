#pragma once

struct Color {
    float r;
    float g;
    float b;
};

Color hsvToRgb(float hue, float saturation, float value);
