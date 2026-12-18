#pragma once

#include "common.hpp"

#include <iostream>
#include <sstream>
#include <string>

namespace lab {

// Пользовательские координаты: начало слева внизу, ось y вверх.
inline double sy(double y) { return kHeight - y; }

inline std::string readLine() {
    std::string line;
    if (!std::getline(std::cin, line)) return std::string();
    for (char& ch : line) {
        if (ch == ',') ch = '.';
    }
    return line;
}

// Запрос числа с консоли. Пустой или некорректный ввод даёт значение по умолчанию.
template <class T>
T ask(const std::string& prompt, T def) {
    std::cout << "  " << prompt << " [" << def << "]: " << std::flush;
    std::istringstream is(readLine());
    T v;
    if (is >> v) return v;
    return def;
}

inline void fail(const char* msg) {
    std::cout << "  Ошибка: " << msg << "\n";
}

// Накопитель времени для интегрирования с фиксированным шагом.
// f(h) возвращает false, чтобы прервать расчёт.
class Stepper {
public:
    explicit Stepper(double h) : h_(h) {}

    template <class F>
    bool run(double dt, F f) {
        acc_ += dt;
        while (acc_ >= h_) {
            if (!f(h_)) return false;
            acc_ -= h_;
        }
        return true;
    }

private:
    double h_;
    double acc_ = 0.0;
};

void task1();
void task2();
void task3();
void task4();
void task5();
void task6();
void task7();
void task8();
void task9();
void task10();
void task11();
void task12();
void task13();
void task14();

}  // namespace lab
