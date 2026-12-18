#include "tasks.hpp"

#include <algorithm>
#include <cmath>

namespace lab {

namespace {

// Качение без проскальзывания по наклонной плоскости.
// inertia = I / (m R^2): 0.5 - сплошной цилиндр, 1 - обод с лёгкими спицами.
void rollOnIncline(const char* title, double inertia, bool spokes) {
    const double alpha = ask("Угол наклона плоскости, град", 30.0);
    const double R = ask("Радиус, м", 0.5);
    const double s0 = ask("Начальное расстояние точки касания от низа плоскости, м", 6.0);
    if (alpha <= 0.0 || alpha >= 90.0 || R <= 0.0 || s0 <= 0.0) {
        fail("нужно 0 < угол < 90, R > 0, расстояние > 0");
        return;
    }
    const double al = deg2rad(alpha);
    // Касание горизонтальной плоскости: центр на высоте R над ней.
    const double sEnd = R * std::tan(al / 2.0);
    if (s0 <= sEnd) {
        fail("тело уже лежит на горизонтальной плоскости, увеличьте расстояние");
        return;
    }
    const double acc = kG * std::sin(al) / (1.0 + inertia);

    const double total = s0 + R;
    const double floorY = 80.0;
    const double scale =
        std::min((kWidth - 300.0) / (total * std::cos(al)),
                 (kHeight - floorY - 40.0) / (total * std::sin(al) + 2.0 * R));
    const double bx = 40.0 + total * std::cos(al) * scale;

    Canvas win(title);
    double t = 0.0, dt = 0.0;
    while (win.beginFrame(dt)) {
        t += dt;
        double s = s0 - 0.5 * acc * t * t;
        bool last = false;
        if (s <= sEnd) {
            s = sEnd;
            last = true;
        }
        // Точка касания и центр (математические координаты, пиксели).
        const double px = bx - s * std::cos(al) * scale;
        const double py = floorY + s * std::sin(al) * scale;
        const double cx = px + R * scale * std::sin(al);
        const double cy = py + R * scale * std::cos(al);
        const double phi = -(s0 - s) / R;  // катится вниз вправо - по часовой

        win.color(0, 0, 0);
        win.line(bx - total * std::cos(al) * scale, sy(floorY + total * std::sin(al) * scale),
                 bx, sy(floorY));
        win.line(bx, sy(floorY), kWidth - 20, sy(floorY));
        win.color(30, 90, 200);
        win.circle(cx, sy(cy), R * scale);
        const int rays = spokes ? 4 : 1;
        for (int i = 0; i < rays; ++i) {
            const double a = phi + i * kPi / 2.0;
            win.line(cx, sy(cy), cx + R * scale * std::cos(a),
                     sy(cy + R * scale * std::sin(a)));
        }
        win.disk(cx, sy(cy), 3);
        win.endFrame();
        if (last) {
            win.pause(1000);
            break;
        }
    }
}

}  // namespace

// 9. Скатывание цилиндра по наклонной плоскости.
void task9() {
    std::cout << "Задание 9. Цилиндр на наклонной плоскости.\n";
    rollOnIncline("Задание 9 - цилиндр на наклонной плоскости (ESC - выход)",
                  0.5, false);
}

// 14. Скатывание колеса с четырьмя спицами.
void task14() {
    std::cout << "Задание 14. Колесо с четырьмя спицами на наклонной плоскости.\n";
    rollOnIncline("Задание 14 - колесо со спицами (ESC - выход)", 1.0, true);
}

// 10. Соударение двух прямоугольных тел.
void task10() {
    std::cout << "Задание 10. Два тела (пиксели, скорости пикс/с, ось x вправо).\n";
    double w1 = ask("Тело 1: ширина", 80.0);
    double h1 = ask("Тело 1: высота", 80.0);
    double m1 = ask("Тело 1: масса", 2.0);
    double x1 = ask("Тело 1: начальная x (левый край)", 150.0);
    double v1 = ask("Тело 1: скорость", 200.0);
    double w2 = ask("Тело 2: ширина", 60.0);
    double h2 = ask("Тело 2: высота", 60.0);
    double m2 = ask("Тело 2: масса", 1.0);
    double x2 = ask("Тело 2: начальная x (левый край)", 600.0);
    double v2 = ask("Тело 2: скорость", -100.0);
    if (w1 <= 0 || h1 <= 0 || m1 <= 0 || w2 <= 0 || h2 <= 0 || m2 <= 0 ||
        x1 < 0.0 || x1 + w1 > x2 || x2 + w2 > kWidth) {
        fail("размеры и массы > 0, тела не должны пересекаться и выходить из окна");
        return;
    }

    const double floorY = 100.0;
    Canvas win("Задание 10 - соударение тел (ESC - выход)");
    Stepper st(0.0005);
    double dt = 0.0;
    while (win.beginFrame(dt)) {
        st.run(dt, [&](double h) {
            x1 += v1 * h;
            x2 += v2 * h;
            if (x1 < 0.0) {
                x1 = -x1;
                v1 = std::fabs(v1);
            }
            if (x2 + w2 > kWidth) {
                x2 = 2.0 * (kWidth - w2) - x2;
                v2 = -std::fabs(v2);
            }
            if (x1 + w1 >= x2 && v1 > v2) {
                const double u1 = ((m1 - m2) * v1 + 2.0 * m2 * v2) / (m1 + m2);
                const double u2 = ((m2 - m1) * v2 + 2.0 * m1 * v1) / (m1 + m2);
                v1 = u1;
                v2 = u2;
                const double overlap = x1 + w1 - x2;
                x1 -= overlap / 2.0;
                x2 += overlap / 2.0;
            }
            return true;
        });
        win.color(0, 0, 0);
        win.line(0, sy(floorY), kWidth, sy(floorY));
        win.color(200, 60, 60);
        win.fillRect(x1, sy(floorY + h1), w1, h1);
        win.color(40, 100, 200);
        win.fillRect(x2, sy(floorY + h2), w2, h2);
        win.endFrame();
    }
}

// 12. Скатывание цилиндра внутри цилиндрического желоба.
void task12() {
    std::cout << "Задание 12. Цилиндр в цилиндрическом желобе.\n";
    const double Rb = ask("Радиус желоба R, м", 1.0);
    const double r = ask("Радиус цилиндра r, м", 0.1);
    const double a = ask("Начальное отклонение от вертикали, град", 40.0);
    if (r <= 0.0 || Rb <= r || std::fabs(a) >= 90.0) {
        fail("нужно 0 < r < R и |a| < 90");
        return;
    }

    const double scale = 320.0 / Rb;
    const Vec2 o{kWidth / 2.0, 400.0};
    const double inertia = 0.5;  // сплошной цилиндр
    const double th0 = deg2rad(a);

    Canvas win("Задание 12 - цилиндр в желобе (ESC - выход)");
    State2 s{th0, 0.0};
    auto f = [&](const State2& u) {
        return State2{u.p, -kG / ((Rb - r) * (1.0 + inertia)) * std::sin(u.q)};
    };
    Stepper st(0.001);
    double dt = 0.0;
    while (win.beginFrame(dt)) {
        st.run(dt, [&](double h) {
            s = rk4(s, h, f);
            return true;
        });
        const double cx = o.x + (Rb - r) * scale * std::sin(s.q);
        const double cy = o.y - (Rb - r) * scale * std::cos(s.q);
        const double phi = (th0 - kPi / 2.0) - (Rb - r) / r * (s.q - th0);

        win.color(0, 0, 0);
        // нижняя половина желоба
        double px = o.x - Rb * scale;
        double py = o.y;
        for (int i = 1; i <= 120; ++i) {
            const double ang = kPi + kPi * i / 120.0;
            const double x = o.x + Rb * scale * std::cos(ang);
            const double y = o.y + Rb * scale * std::sin(ang);
            win.line(px, sy(py), x, sy(y));
            px = x;
            py = y;
        }
        win.color(30, 90, 200);
        win.circle(cx, sy(cy), r * scale);
        win.line(cx, sy(cy), cx + r * scale * std::cos(phi),
                 sy(cy + r * scale * std::sin(phi)));
        win.disk(cx, sy(cy), 3);
        win.endFrame();
    }
}

}  // namespace lab
