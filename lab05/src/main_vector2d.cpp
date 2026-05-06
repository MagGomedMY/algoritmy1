#include "Vector2D.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

void initConsole() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
}

}  // namespace

int main() {
    initConsole();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "=== Лабораторная работа 5, средний уровень (вариант 3): Vector2D ===\n";

    Vector2D v1(3.0, 4.0);
    Vector2D v2(1.0, 2.0);

    std::cout << "v1 = " << v1 << ", длина v1() = " << v1() << "\n";
    std::cout << "v2 = " << v2 << ", длина v2() = " << v2() << "\n";

    std::cout << "v1 + v2 = " << (v1 + v2) << ", v1 - v2 = " << (v1 - v2) << "\n";
    std::cout << "2.5 * v2 = " << (2.5 * v2) << ", v1 / 2 = " << (v1 / 2.0) << "\n";
    std::cout << "Функтор v2(3.0) = " << v2(3.0) << "\n";
    std::cout << "Скалярное произведение (v1 dot v2) = " << v1.dot(v2) << "\n";
    std::cout << "Векторное произведение (v1 cross v2) = " << v1.cross(v2) << "\n";

    std::cout << "Сравнение по длине: v1 > v2 -> " << (v1 > v2 ? "да" : "нет")
              << ", v1 == v2 -> " << (v1 == v2 ? "да" : "нет") << "\n";

    Vector2D v3(v2);
    std::cout << "Постфиксный v3++ = " << (v3++) << ", после него v3 = " << v3 << "\n";
    std::cout << "Префиксный ++v3 = " << (++v3) << "\n";
    v3 += Vector2D(2.0, -1.0);
    v3 *= 2.0;
    std::cout << "После v3 += (2, -1) и v3 *= 2: " << v3 << "\n";

    Vector2D userVec;
    std::cout << "Введите координаты вектора (x y): ";
    if (std::cin >> userVec) {
        std::cout << "Пользовательский вектор: " << userVec
                  << ", длина = " << userVec.length()
                  << ", v1 dot userVec = " << v1.dot(userVec)
                  << ", v1 cross userVec = " << v1.cross(userVec) << "\n";
    }

    try {
        std::cout << (v1 / 0.0) << "\n";
    } catch (const std::invalid_argument& ex) {
        std::cout << "Проверка деления на 0: " << ex.what() << "\n";
    }

    return 0;
}
