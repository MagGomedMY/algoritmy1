#include "IntVector.h"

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

    std::cout << "=== Лабораторная работа 4, средний уровень (вариант 3): IntVector ===\n";

    IntVector vec;
    std::cout << "1. Пустой вектор: isEmpty=" << (vec.isEmpty() ? "да" : "нет") << ", ";
    vec.print();

    vec.pushBack(10);
    vec.pushBack(25);
    vec.pushBack(30);
    vec.pushBack(15);
    vec.pushBack(40);
    std::cout << "2. После pushBack(10, 25, 30, 15, 40): ";
    vec.print();

    vec.insert(2, 99);
    vec.remove(4);
    std::cout << "3. После insert(2, 99) и remove(4): ";
    vec.print();

    std::cout << std::fixed << std::setprecision(2)
              << "4. sum() = " << vec.sum()
              << ", average() = " << vec.average()
              << ", find(99) = " << vec.find(99) << "\n";

    IntVector copied(vec);
    copied[0] = -50;
    std::cout << "5. Глубокое копирование (оригинал и измененная копия):\n   vec:    ";
    vec.print();
    std::cout << "   copied: ";
    copied.print();

    IntVector assigned(3, 7);
    assigned = vec;
    assigned.popBack();
    assigned.resize(6, 5);
    std::cout << "6. После operator=, popBack() и resize(6, 5): ";
    assigned.print();
    std::cout << "   assigned.sum() = " << assigned.sum()
              << ", assigned.average() = " << assigned.average() << "\n";

    try {
        std::cout << vec[100] << "\n";
    } catch (const std::out_of_range& ex) {
        std::cout << "7. Проверка выхода за границы: " << ex.what() << "\n";
    }

    vec.clear();
    std::cout << "8. После clear(): isEmpty=" << (vec.isEmpty() ? "да" : "нет") << ", ";
    vec.print();

    try {
        std::cout << vec.average() << "\n";
    } catch (const std::underflow_error& ex) {
        std::cout << "9. Проверка average() на пустом векторе: " << ex.what() << "\n";
    }

    return 0;
}
