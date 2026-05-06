#include "Fraction.h"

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

    std::cout << "=== Лабораторная работа 5, базовый уровень (вариант 3): Fraction ===\n";

    Fraction f1(1, 6, 8);
    Fraction f2(0, 7, 4);
    Fraction f3(-2, 1, 3);
    Fraction f4(f1);

    std::cout << "f1 (из 1 6/8) = " << f1 << "\n";
    std::cout << "f2 (из 0 7/4) = " << f2 << "\n";
    std::cout << "f3 (из -2 1/3) = " << f3 << "\n";
    std::cout << "f1 == f2: " << (f1 == f2 ? "да" : "нет")
              << ", f1 != f3: " << (f1 != f3 ? "да" : "нет")
              << ", f1 == f4 (копия): " << (f1 == f4 ? "да" : "нет") << "\n";

    std::cout << "f1 + f3 = " << (f1 + f3) << "\n";
    std::cout << "f1 - f3 = " << (f1 - f3) << "\n";
    std::cout << "f1 * f3 = " << (f1 * f3) << "\n";
    std::cout << "f1 / f3 = " << (f1 / f3) << "\n";

    Fraction userFrac;
    std::cout << "Введите дробь (целая_часть числитель знаменатель): ";
    try {
        if (std::cin >> userFrac) {
            std::cout << "Введенная нормализованная дробь: " << userFrac
                      << " (десятичное значение: " << userFrac.toDouble() << ")\n";
        }
    } catch (const std::invalid_argument& ex) {
        std::cout << "Ошибка ввода: " << ex.what() << "\n";
    }

    try {
        Fraction zero;
        std::cout << (f1 / zero) << "\n";
    } catch (const std::invalid_argument& ex) {
        std::cout << "Проверка деления на 0: " << ex.what() << "\n";
    }

    return 0;
}
