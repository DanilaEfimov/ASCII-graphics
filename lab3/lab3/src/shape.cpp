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
