#include "common.hpp"

#include <algorithm>
#include <stdexcept>

namespace lab {

Canvas::Canvas(const std::string& title) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        throw std::runtime_error(std::string("SDL_Init: ") + SDL_GetError());
    }
    window_ = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED,
                               SDL_WINDOWPOS_CENTERED, kWidth, kHeight,
                               SDL_WINDOW_SHOWN);
    if (!window_) {
        const std::string msg = SDL_GetError();
        SDL_Quit();
        throw std::runtime_error("SDL_CreateWindow: " + msg);
    }
    renderer_ = SDL_CreateRenderer(
        window_, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer_) {
        renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_SOFTWARE);
    }
    if (!renderer_) {
        const std::string msg = SDL_GetError();
        SDL_DestroyWindow(window_);
        SDL_Quit();
        throw std::runtime_error("SDL_CreateRenderer: " + msg);
    }
    last_ = SDL_GetPerformanceCounter();
}

Canvas::~Canvas() {
    SDL_DestroyRenderer(renderer_);
    SDL_DestroyWindow(window_);
    SDL_Quit();
}

void Canvas::pump() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) {
            quit_ = true;
        } else if (e.type == SDL_KEYDOWN &&
                   e.key.keysym.sym == SDLK_ESCAPE) {
            quit_ = true;
        }
    }
}

bool Canvas::beginFrame(double& dt) {
    pump();
    if (quit_) return false;
    const Uint64 now = SDL_GetPerformanceCounter();
    dt = static_cast<double>(now - last_) /
         static_cast<double>(SDL_GetPerformanceFrequency());
    last_ = now;
    if (dt > 0.05) dt = 0.05;
    SDL_SetRenderDrawColor(renderer_, 255, 255, 255, 255);
    SDL_RenderClear(renderer_);
    SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 255);
    return true;
}

void Canvas::endFrame() {
    SDL_RenderPresent(renderer_);
    SDL_Delay(1);
}

void Canvas::pause(int ms) {
    const Uint32 end = SDL_GetTicks() + static_cast<Uint32>(ms);
    while (!quit_ && SDL_GetTicks() < end) {
        pump();
        SDL_Delay(10);
    }
}

void Canvas::setTitle(const std::string& title) {
    SDL_SetWindowTitle(window_, title.c_str());
}

void Canvas::color(Uint8 r, Uint8 g, Uint8 b) {
    SDL_SetRenderDrawColor(renderer_, r, g, b, 255);
}

void Canvas::line(double x1, double y1, double x2, double y2) {
    SDL_RenderDrawLineF(renderer_, static_cast<float>(x1),
                        static_cast<float>(y1), static_cast<float>(x2),
                        static_cast<float>(y2));
}

void Canvas::circle(double cx, double cy, double r) {
    const int n = std::clamp(static_cast<int>(r), 32, 180);
    double px = cx + r;
    double py = cy;
    for (int i = 1; i <= n; ++i) {
        const double a = 2.0 * kPi * i / n;
        const double x = cx + r * std::cos(a);
        const double y = cy + r * std::sin(a);
        line(px, py, x, y);
        px = x;
        py = y;
    }
}

void Canvas::disk(double cx, double cy, double r) {
    const int ir = static_cast<int>(std::ceil(r));
    for (int dy = -ir; dy <= ir; ++dy) {
        const double h = std::sqrt(std::max(0.0, r * r - double(dy) * dy));
        line(cx - h, cy + dy, cx + h, cy + dy);
    }
}

void Canvas::rect(double x, double y, double w, double h) {
    const SDL_FRect rc{static_cast<float>(x), static_cast<float>(y),
                       static_cast<float>(w), static_cast<float>(h)};
    SDL_RenderDrawRectF(renderer_, &rc);
}

void Canvas::fillRect(double x, double y, double w, double h) {
    const SDL_FRect rc{static_cast<float>(x), static_cast<float>(y),
                       static_cast<float>(w), static_cast<float>(h)};
    SDL_RenderFillRectF(renderer_, &rc);
}

void Canvas::spring(Vec2 a, Vec2 b, double amp, int coils) {
    const double dx = b.x - a.x;
    const double dy = b.y - a.y;
    const double len = std::hypot(dx, dy);
    if (len < 1e-6) return;
    const double ux = dx / len, uy = dy / len;
    const double nx = -uy, ny = ux;
    const double lead = std::min(len * 0.15, 20.0);
    const double body = len - 2.0 * lead;
    if (body <= 0.0) {
        line(a.x, a.y, b.x, b.y);
        return;
    }
    const int n = std::max(1, coils) * 2;
    Vec2 prev{a.x + ux * lead, a.y + uy * lead};
    line(a.x, a.y, prev.x, prev.y);
    for (int i = 0; i < n; ++i) {
        const double t = (i + 0.5) / n;
        const double side = (i % 2 == 0) ? 1.0 : -1.0;
        const Vec2 p{a.x + ux * (lead + body * t) + nx * amp * side,
                     a.y + uy * (lead + body * t) + ny * amp * side};
        line(prev.x, prev.y, p.x, p.y);
        prev = p;
    }
    const Vec2 end{a.x + ux * (lead + body), a.y + uy * (lead + body)};
    line(prev.x, prev.y, end.x, end.y);
    line(end.x, end.y, b.x, b.y);
}

}  // namespace lab
