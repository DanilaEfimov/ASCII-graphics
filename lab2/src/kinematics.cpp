#include "tasks.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <utility>
#include <vector>

namespace lab {

namespace {

Vec2 rotateAround(Vec2 p, Vec2 c, double a) {
    const double dx = p.x - c.x;
    const double dy = p.y - c.y;
    return Vec2{c.x + dx * std::cos(a) - dy * std::sin(a),
                c.y + dx * std::sin(a) + dy * std::cos(a)};
}

}  // namespace

// 1. Вращение отрезка вокруг заданной точки.
void task1() {
    std::cout << "Задание 1. Вращение отрезка. Координаты в пикселях, "
                 "начало слева внизу.\n";
    Vec2 a, b, c;
    a.x = ask("x1", 300.0);
    a.y = ask("y1", 300.0);
    b.x = ask("x2", 520.0);
    b.y = ask("y2", 420.0);
    c.x = ask("Центр вращения x", 450.0);
    c.y = ask("Центр вращения y", 300.0);
    const double w = ask("Угловая скорость, град/с (против часовой > 0)", 90.0);

    Canvas win("Задание 1 - вращение отрезка (ESC - выход)");
    const double ra = std::hypot(a.x - c.x, a.y - c.y);
    const double rb = std::hypot(b.x - c.x, b.y - c.y);
    double t = 0.0, dt = 0.0;
    while (win.beginFrame(dt)) {
        t += dt;
        const double ang = deg2rad(w) * t;
        const Vec2 p = rotateAround(a, c, ang);
        const Vec2 q = rotateAround(b, c, ang);
        win.color(210, 210, 210);
        win.circle(c.x, sy(c.y), ra);
        win.circle(c.x, sy(c.y), rb);
        win.color(0, 0, 0);
        win.line(p.x, sy(p.y), q.x, sy(q.y));
        win.color(200, 0, 0);
        win.disk(c.x, sy(c.y), 4);
        win.endFrame();
    }
}

// 2. Вращение треугольника вокруг центра масс.
void task2() {
    std::cout << "Задание 2. Вращение треугольника вокруг центроида.\n";
    Vec2 p[3];
    p[0].x = ask("x1", 350.0);
    p[0].y = ask("y1", 200.0);
    p[1].x = ask("x2", 550.0);
    p[1].y = ask("y2", 220.0);
    p[2].x = ask("x3", 430.0);
    p[2].y = ask("y3", 420.0);
    const double w = ask("Угловая скорость, град/с (против часовой > 0)", 60.0);

    const Vec2 c{(p[0].x + p[1].x + p[2].x) / 3.0,
                 (p[0].y + p[1].y + p[2].y) / 3.0};
    Canvas win("Задание 2 - вращение треугольника (ESC - выход)");
    double t = 0.0, dt = 0.0;
    while (win.beginFrame(dt)) {
        t += dt;
        const double ang = deg2rad(w) * t;
        Vec2 q[3];
        for (int i = 0; i < 3; ++i) q[i] = rotateAround(p[i], c, ang);
        win.color(0, 0, 0);
        for (int i = 0; i < 3; ++i) {
            const Vec2& u = q[i];
            const Vec2& v = q[(i + 1) % 3];
            win.line(u.x, sy(u.y), v.x, sy(v.y));
        }
        win.color(200, 0, 0);
        win.disk(c.x, sy(c.y), 3);
        win.endFrame();
    }
}

// 3. Падение упругого шарика с отражениями.
void task3() {
    std::cout << "Задание 3. Упругий шарик.\n";
    const double H = ask("Начальная высота H, м", 5.0);
    const double k = ask("Коэффициент отражения k (0..1)", 0.8);
    const double hmin = ask("Минимальная высота отскока h, м", 0.05);
    if (H <= 0.0 || k < 0.0 || k > 1.0 || hmin <= 0.0) {
        fail("нужно H > 0, 0 <= k <= 1, h > 0");
        return;
    }

    const double r = 15.0;
    const double floorY = 60.0;
    const double scale = (kHeight - floorY - 2.0 * r - 30.0) / H;
    Canvas win("Задание 3 - прыгающий шарик (ESC - выход)");

    double y = H, v = 0.0, dt = 0.0;
    bool alive = true;
    Stepper st(0.0005);
    while (win.beginFrame(dt)) {
        alive = st.run(dt, [&](double h) {
            y += v * h - 0.5 * kG * h * h;
            v -= kG * h;
            if (y <= 0.0 && v < 0.0) {
                y = 0.0;
                v = -k * v;
                if (v * v / (2.0 * kG) < hmin) return false;
            }
            return true;
        });
        win.color(0, 0, 0);
        win.line(0, sy(floorY), kWidth, sy(floorY));
        win.color(30, 90, 200);
        win.disk(kWidth / 2.0, sy(floorY + y * scale + r), r);
        win.endFrame();
        if (!alive) {
            win.pause(800);
            break;
        }
    }
}

// 6. Движение снаряда с циклическим вводом V и a.
void task6() {
    std::cout << "Задание 6. Снаряд. Введите V (м/с) и угол a (град) через "
                 "пробел, например: 40 55\n"
                 "Пустая строка или q - выход. ESC в окне - тоже выход.\n";
    Canvas win("Задание 6 - движение снаряда (ESC - выход)");
    const double x0 = 60.0;
    const double floorY = 50.0;

    while (!win.closed()) {
        std::cout << "V a > " << std::flush;
        const std::string line = readLine();
        if (line.empty() || line[0] == 'q' || line[0] == 'Q') break;
        std::istringstream is(line);
        double V = 0.0, a = 0.0;
        if (!(is >> V >> a) || V <= 0.0 || a <= 0.0 || a >= 90.0) {
            fail("нужно V > 0 и 0 < a < 90");
            continue;
        }
        const double ar = deg2rad(a);
        const double tf = 2.0 * V * std::sin(ar) / kG;
        const double range = V * V * std::sin(2.0 * ar) / kG;
        const double hmax = V * V * std::sin(ar) * std::sin(ar) / (2.0 * kG);
        const double scale =
            std::min((kWidth - 2.0 * x0) / std::max(range, 1e-9),
                     (kHeight - floorY - 60.0) / std::max(hmax, 1e-9));
        std::ostringstream title;
        title.setf(std::ios::fixed);
        title.precision(2);
        title << "Задание 6: дальность " << range << " м, макс. высота "
              << hmax << " м, время полёта " << tf << " с";
        win.setTitle(title.str());

        std::vector<Vec2> trail;
        double t = 0.0, dt = 0.0;
        while (win.beginFrame(dt)) {
            t += dt;
            bool last = false;
            if (t >= tf) {
                t = tf;
                last = true;
            }
            const double x = V * std::cos(ar) * t;
            const double y = std::max(0.0, V * std::sin(ar) * t - 0.5 * kG * t * t);
            const Vec2 s{x0 + x * scale, sy(floorY + y * scale)};
            trail.push_back(s);
            win.color(0, 0, 0);
            win.line(0, sy(floorY), kWidth, sy(floorY));
            win.color(160, 160, 220);
            for (std::size_t i = 1; i < trail.size(); ++i) {
                win.line(trail[i - 1].x, trail[i - 1].y, trail[i].x,
                         trail[i].y);
            }
            win.color(200, 40, 40);
            win.disk(s.x, s.y, 6);
            win.endFrame();
            if (last) break;
        }
    }
}

// 7. Шарик в прямоугольной области.
void task7() {
    std::cout << "Задание 7. Шарик в прямоугольнике (пиксели, y вверх).\n";
    double x1 = ask("x1", 100.0);
    double y1 = ask("y1", 100.0);
    double x2 = ask("x2", 800.0);
    double y2 = ask("y2", 500.0);
    double x = ask("Начальная x", 200.0);
    double y = ask("Начальная y", 200.0);
    double vx = ask("Vx, пикс/с", 300.0);
    double vy = ask("Vy, пикс/с", 220.0);
    if (x1 > x2) std::swap(x1, x2);
    if (y1 > y2) std::swap(y1, y2);

    const double r = 10.0;
    if (x - r < x1 || x + r > x2 || y - r < y1 || y + r > y2) {
        fail("начальная точка должна лежать внутри области (с учётом радиуса)");
        return;
    }

    Canvas win("Задание 7 - шарик в прямоугольнике (ESC - выход)");
    std::deque<Vec2> trail;
    Stepper st(0.001);
    double dt = 0.0;
    while (win.beginFrame(dt)) {
        st.run(dt, [&](double h) {
            x += vx * h;
            y += vy * h;
            if (x - r < x1) {
                x = 2.0 * (x1 + r) - x;
                vx = std::fabs(vx);
            } else if (x + r > x2) {
                x = 2.0 * (x2 - r) - x;
                vx = -std::fabs(vx);
            }
            if (y - r < y1) {
                y = 2.0 * (y1 + r) - y;
                vy = std::fabs(vy);
            } else if (y + r > y2) {
                y = 2.0 * (y2 - r) - y;
                vy = -std::fabs(vy);
            }
            return true;
        });
        trail.push_back(Vec2{x, y});
        if (trail.size() > 300) trail.pop_front();

        win.color(0, 0, 0);
        win.rect(x1, sy(y2), x2 - x1, y2 - y1);
        win.color(200, 200, 235);
        for (std::size_t i = 1; i < trail.size(); ++i) {
            win.line(trail[i - 1].x, sy(trail[i - 1].y), trail[i].x,
                     sy(trail[i].y));
        }
        win.color(200, 40, 40);
        win.disk(x, sy(y), r);
        win.endFrame();
    }
}

// 13. Шарик в треугольной области.
void task13() {
    std::cout << "Задание 13. Шарик в треугольнике (пиксели, y вверх).\n";
    Vec2 p[3];
    p[0].x = ask("Ax", 150.0);
    p[0].y = ask("Ay", 100.0);
    p[1].x = ask("Bx", 750.0);
    p[1].y = ask("By", 120.0);
    p[2].x = ask("Cx", 400.0);
    p[2].y = ask("Cy", 520.0);
    double x = ask("Начальная x", 400.0);
    double y = ask("Начальная y", 250.0);
    double vx = ask("Vx, пикс/с", 250.0);
    double vy = ask("Vy, пикс/с", 170.0);

    const double r = 8.0;
    const double area = (p[1].x - p[0].x) * (p[2].y - p[0].y) -
                        (p[2].x - p[0].x) * (p[1].y - p[0].y);
    if (std::fabs(area) < 1e-6) {
        fail("вершины лежат на одной прямой");
        return;
    }
    if (area < 0.0) std::swap(p[1], p[2]);

    // Внутренние нормали сторон при обходе против часовой стрелки.
    Vec2 nrm[3];
    for (int i = 0; i < 3; ++i) {
        const Vec2& a = p[i];
        const Vec2& b = p[(i + 1) % 3];
        const double len = std::hypot(b.x - a.x, b.y - a.y);
        nrm[i] = Vec2{-(b.y - a.y) / len, (b.x - a.x) / len};
    }
    auto dist = [&](int i, double px, double py) {
        return (px - p[i].x) * nrm[i].x + (py - p[i].y) * nrm[i].y;
    };
    for (int i = 0; i < 3; ++i) {
        if (dist(i, x, y) < r) {
            fail("начальная точка должна лежать внутри треугольника");
            return;
        }
    }

    Canvas win("Задание 13 - шарик в треугольнике (ESC - выход)");
    std::deque<Vec2> trail;
    Stepper st(0.0005);
    double dt = 0.0;
    while (win.beginFrame(dt)) {
        st.run(dt, [&](double h) {
            x += vx * h;
            y += vy * h;
            for (int i = 0; i < 3; ++i) {
                const double d = dist(i, x, y);
                if (d < r) {
                    x += nrm[i].x * (r - d);
                    y += nrm[i].y * (r - d);
                    const double vn = vx * nrm[i].x + vy * nrm[i].y;
                    if (vn < 0.0) {
                        vx -= 2.0 * vn * nrm[i].x;
                        vy -= 2.0 * vn * nrm[i].y;
                    }
                }
            }
            return true;
        });
        trail.push_back(Vec2{x, y});
        if (trail.size() > 300) trail.pop_front();

        win.color(0, 0, 0);
        for (int i = 0; i < 3; ++i) {
            const Vec2& a = p[i];
            const Vec2& b = p[(i + 1) % 3];
            win.line(a.x, sy(a.y), b.x, sy(b.y));
        }
        win.color(200, 200, 235);
        for (std::size_t i = 1; i < trail.size(); ++i) {
            win.line(trail[i - 1].x, sy(trail[i - 1].y), trail[i].x,
                     sy(trail[i].y));
        }
        win.color(200, 40, 40);
        win.disk(x, sy(y), r);
        win.endFrame();
    }
}

}  // namespace lab
