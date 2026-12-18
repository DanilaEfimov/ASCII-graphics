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
