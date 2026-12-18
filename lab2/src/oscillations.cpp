#include "tasks.hpp"

#include <algorithm>
#include <cmath>

namespace lab {

// 4. Математический маятник (нелинейное уравнение, РК4).
void task4() {
    std::cout << "Задание 4. Математический маятник.\n";
    const double L = ask("Длина нити L, м", 2.0);
    const double a = ask("Начальное отклонение, град", 40.0);
    if (L <= 0.0 || std::fabs(a) >= 180.0) {
        fail("нужно L > 0 и |a| < 180");
        return;
    }

    const Vec2 pivot{kWidth / 2.0, 60.0};
    const double scale = 400.0 / L;
    const double r = 18.0;

    std::ostringstream title;
    title.setf(std::ios::fixed);
    title.precision(3);
    title << "Задание 4 - маятник, T(малые углы) = "
          << 2.0 * kPi * std::sqrt(L / kG) << " с (ESC - выход)";
    Canvas win(title.str());

    State2 s{deg2rad(a), 0.0};
    auto f = [&](const State2& u) {
        return State2{u.p, -kG / L * std::sin(u.q)};
    };
    Stepper st(0.001);
    double dt = 0.0;
    while (win.beginFrame(dt)) {
        st.run(dt, [&](double h) {
            s = rk4(s, h, f);
            return true;
        });
        const double bx = pivot.x + L * scale * std::sin(s.q);
        const double by = pivot.y + L * scale * std::cos(s.q);
        win.color(0, 0, 0);
        win.line(pivot.x - 60, pivot.y, pivot.x + 60, pivot.y);
        win.line(pivot.x, pivot.y, bx, by);
        win.color(30, 90, 200);
        win.disk(bx, by, r);
        win.endFrame();
    }
}

// 5. Вертикальные колебания груза на пружине.
void task5() {
    std::cout << "Задание 5. Груз на пружине.\n";
    const double L = ask("Длина недеформированной пружины L, м", 0.5);
    const double C = ask("Коэффициент упругости C, Н/м", 50.0);
    const double m = ask("Масса m, кг", 0.5);
    const double h = ask("Смещение вниз из равновесия h, см", 10.0);
    if (L <= 0.0 || C <= 0.0 || m <= 0.0 || h <= 0.0) {
        fail("все параметры должны быть положительными");
        return;
    }

    const double A = h / 100.0;
    const double stretch = m * kG / C;
    const double Le = L + stretch;
    const double omega = std::sqrt(C / m);
    const double top = 40.0;
    const double r = 15.0;
    const double scale = (kHeight - top - 60.0) / (Le + A);

    std::ostringstream title;
    title.setf(std::ios::fixed);
    title.precision(3);
    title << "Задание 5 - груз на пружине, T = "
          << 2.0 * kPi / omega << " с (ESC - выход)";
    Canvas win(title.str());

    double t = 0.0, dt = 0.0;
    while (win.beginFrame(dt)) {
        t += dt;
        const double x = A * std::cos(omega * t);  // вниз от равновесия
        const double cy = top + (Le + x) * scale + r;
        const double cx = kWidth / 2.0;
        win.color(0, 0, 0);
        win.line(cx - 80, top, cx + 80, top);
        win.spring(Vec2{cx, top}, Vec2{cx, cy - r}, 14.0, 12);
        win.color(30, 90, 200);
        win.disk(cx, cy, r);
        win.color(190, 190, 190);
        const double eq = top + Le * scale + r;
        win.line(cx + 40, eq, cx + 120, eq);
        win.endFrame();
    }
}

// 8. Шарик между двумя пружинами.
void task8() {
    std::cout << "Задание 8. Шарик между двумя пружинами.\n";
    const double l1 = ask("Длина левой пружины l1, м", 0.4);
    const double l2 = ask("Длина правой пружины l2, м", 0.4);
    const double r = ask("Радиус шарика r, м", 0.1);
    const double c1 = ask("Жёсткость левой c1, Н/м", 30.0);
    const double c2 = ask("Жёсткость правой c2, Н/м", 50.0);
    const double m = ask("Масса m, кг", 1.0);
    const double d = ask("Начальное смещение влево d, м", 0.15);
    if (l1 <= 0.0 || l2 <= 0.0 || r <= 0.0 || c1 <= 0.0 || c2 <= 0.0 ||
        m <= 0.0 || d <= 0.0 || d >= l1) {
        fail("параметры положительные, смещение d < l1");
        return;
    }

    const double L = l1 + l2 + 2.0 * r;
    const double scale = (kWidth - 120.0) / L;
    const double wallL = 60.0;
    const double wallR = wallL + L * scale;
    const double cy = kHeight / 2.0;

    Canvas win("Задание 8 - шарик между пружинами (ESC - выход)");
    State2 s{r + l1 - d, 0.0};
    auto f = [&](const State2& u) {
        const double force =
            -c1 * (u.q - r - l1) + c2 * (L - u.q - r - l2);
        return State2{u.p, force / m};
    };
    Stepper st(0.001);
    double dt = 0.0;
    while (win.beginFrame(dt)) {
        st.run(dt, [&](double h) {
            s = rk4(s, h, f);
            return true;
        });
        const double bx = wallL + s.q * scale;
        win.color(0, 0, 0);
        win.fillRect(wallL - 8, cy - 70, 8, 140);
        win.fillRect(wallR, cy - 70, 8, 140);
        win.line(wallL, cy + 70, wallR, cy + 70);
        win.spring(Vec2{wallL, cy}, Vec2{bx - r * scale, cy}, 14.0, 10);
        win.spring(Vec2{bx + r * scale, cy}, Vec2{wallR, cy}, 14.0, 10);
        win.color(30, 90, 200);
        win.disk(bx, cy, r * scale);
        win.endFrame();
    }
}

// 11. Колебания плавающего тела (прямоугольный параллелепипед).
void task11() {
    std::cout << "Задание 11. Плавающее тело.\n";
    const double a = ask("Ширина тела a, м", 0.4);
    const double b = ask("Глубина тела b, м", 0.4);
    const double H = ask("Высота тела H, м", 0.2);
    const double m = ask("Масса m, кг", 8.0);
    const double d = ask("Смещение вниз d, см", 3.0);
    const double rho = 1000.0;
    if (a <= 0.0 || b <= 0.0 || H <= 0.0 || m <= 0.0 || d < 0.0) {
        fail("параметры должны быть положительными");
        return;
    }
    const double S = a * b;
    if (m >= rho * S * H) {
        fail("тело тяжелее вытесненной воды при полном погружении - утонет");
        return;
    }

    const double s0 = m / (rho * S);  // равновесная осадка
    std::ostringstream title;
    title.setf(std::ios::fixed);
    title.precision(3);
    title << "Задание 11 - плавающее тело, осадка " << s0 << " м, T = "
          << 2.0 * kPi * std::sqrt(m / (rho * kG * S)) << " с (ESC - выход)";
    Canvas win(title.str());

    const double scale = std::min(220.0 / H, 350.0 / a);
    const double levelY = 300.0;
    const double tankL = 150.0, tankR = 750.0, tankB = 540.0;

    State2 s{d / 100.0, 0.0};  // x - смещение вниз от равновесия
    auto f = [&](const State2& u) {
        const double sub = std::clamp(s0 + u.q, 0.0, H);
        return State2{u.p, kG - rho * kG * S * sub / m};
    };
    Stepper st(0.0005);
    double dt = 0.0;
    while (win.beginFrame(dt)) {
        st.run(dt, [&](double h) {
            s = rk4(s, h, f);
            return true;
        });
        win.color(170, 210, 245);
        win.fillRect(tankL, levelY, tankR - tankL, tankB - levelY);
        win.color(0, 0, 0);
        win.line(tankL, 150, tankL, tankB);
        win.line(tankL, tankB, tankR, tankB);
        win.line(tankR, 150, tankR, tankB);

        const double bw = a * scale;
        const double bh = H * scale;
        const double topY = levelY + (s0 + s.q - H) * scale;
        win.color(170, 110, 50);
        win.fillRect(kWidth / 2.0 - bw / 2.0, topY, bw, bh);
        win.color(0, 0, 0);
        win.rect(kWidth / 2.0 - bw / 2.0, topY, bw, bh);
        win.color(40, 100, 200);
        win.line(tankL, levelY, kWidth / 2.0 - bw / 2.0, levelY);
        win.line(kWidth / 2.0 + bw / 2.0, levelY, tankR, levelY);
        win.endFrame();
    }
}

}  // namespace lab
