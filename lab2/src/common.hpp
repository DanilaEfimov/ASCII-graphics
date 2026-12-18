#pragma once

#include <SDL.h>

#include <cmath>
#include <string>

namespace lab {

constexpr int kWidth = 900;
constexpr int kHeight = 600;
constexpr double kPi = 3.14159265358979323846;
constexpr double kG = 9.81;

inline double deg2rad(double d) { return d * kPi / 180.0; }

struct Vec2 {
    double x = 0.0;
    double y = 0.0;
};

// Состояние системы с одной степенью свободы: координата q и её скорость p.
struct State2 {
    double q;
    double p;
};

// Один шаг метода Рунге-Кутты 4-го порядка. f(State2) возвращает производные.
template <class F>
State2 rk4(const State2& s, double h, F f) {
    auto add = [](const State2& a, const State2& d, double k) {
        return State2{a.q + d.q * k, a.p + d.p * k};
    };
    const State2 k1 = f(s);
    const State2 k2 = f(add(s, k1, h / 2));
    const State2 k3 = f(add(s, k2, h / 2));
    const State2 k4 = f(add(s, k3, h));
    return State2{s.q + h / 6.0 * (k1.q + 2 * k2.q + 2 * k3.q + k4.q),
                  s.p + h / 6.0 * (k1.p + 2 * k2.p + 2 * k3.p + k4.p)};
}

// Окно с простыми примитивами. Цикл анимации:
//   while (win.beginFrame(dt)) { ...рисуем...; win.endFrame(); }
// beginFrame возвращает false после ESC или закрытия окна.
class Canvas {
public:
    explicit Canvas(const std::string& title);
    ~Canvas();
    Canvas(const Canvas&) = delete;
    Canvas& operator=(const Canvas&) = delete;

    bool beginFrame(double& dt);
    void endFrame();
    void pause(int ms);
    void setTitle(const std::string& title);
    bool closed() const { return quit_; }

    void color(Uint8 r, Uint8 g, Uint8 b);
    void line(double x1, double y1, double x2, double y2);
    void circle(double cx, double cy, double r);
    void disk(double cx, double cy, double r);
    void rect(double x, double y, double w, double h);
    void fillRect(double x, double y, double w, double h);
    // Пружина-зигзаг от a до b; amp - размах, coils - число витков.
    void spring(Vec2 a, Vec2 b, double amp, int coils);

private:
    void pump();

    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;
    bool quit_ = false;
    Uint64 last_ = 0;
};

}  // namespace lab
