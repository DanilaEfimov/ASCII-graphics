#include "tasks.hpp"

#include <exception>
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

struct Entry {
    const char* title;
    void (*run)();
};

const Entry kEntries[] = {
    {"Вращение отрезка", lab::task1},
    {"Вращение треугольника", lab::task2},
    {"Упругий шарик, падение и отскоки", lab::task3},
    {"Математический маятник", lab::task4},
    {"Груз на вертикальной пружине", lab::task5},
    {"Движение снаряда", lab::task6},
    {"Шарик в прямоугольной области", lab::task7},
    {"Шарик между двумя пружинами", lab::task8},
    {"Цилиндр на наклонной плоскости", lab::task9},
    {"Соударение двух тел", lab::task10},
    {"Плавающее тело", lab::task11},
    {"Цилиндр в цилиндрическом желобе", lab::task12},
    {"Шарик в треугольной области", lab::task13},
    {"Колесо с четырьмя спицами на наклонной плоскости", lab::task14},
};

constexpr int kCount = static_cast<int>(sizeof(kEntries) / sizeof(kEntries[0]));

}  // namespace

int main(int, char**) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    std::cout << "Лабораторная работа 2. Вывод движущихся изображений\n";
    while (true) {
        std::cout << "\n";
        for (int i = 0; i < kCount; ++i) {
            std::cout << (i + 1 < 10 ? "  " : " ") << i + 1 << ". "
                      << kEntries[i].title << "\n";
        }
        std::cout << "  0. Выход\n> " << std::flush;

        std::string line;
        if (!std::getline(std::cin, line)) break;
        int n = -1;
        try {
            n = std::stoi(line);
        } catch (const std::exception&) {
            n = -1;
        }
        if (n == 0) break;
        if (n < 1 || n > kCount) {
            std::cout << "Введите число от 0 до " << kCount << "\n";
            continue;
        }
        try {
            kEntries[n - 1].run();
        } catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << "\n";
        }
    }
    return 0;
}
