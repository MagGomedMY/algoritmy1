#include "Product.h"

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

    std::cout << "=== Лабораторная работа 3, базовый уровень (вариант 3): Product ===\n";

    Product emptyItem;
    std::cout << "1. Конструктор по умолчанию: " << emptyItem.toString() << "\n";

    Product keyboard(3490.50, 4);
    std::cout << "2. Параметризованный конструктор: " << keyboard.toString() << "\n";

    Product copyKeyboard(keyboard);
    copyKeyboard.setQuantity(6);
    std::cout << "3. Копия после изменения количества: " << copyKeyboard.toString() << "\n";

    double userPrice = 0.0;
    int userQty = 0;
    std::cout << "Введите цену и количество товара: ";
    if (std::cin >> userPrice >> userQty) {
        try {
            Product customItem(userPrice, userQty);
            std::cout << "4. Введенный объект: " << customItem.toString() << "\n";
        } catch (const std::invalid_argument& ex) {
            std::cout << "Ошибка валидации: " << ex.what() << "\n";
        }
    }

    try {
        emptyItem.setPrice(-100.0);
    } catch (const std::invalid_argument& ex) {
        std::cout << "5. Проверка некорректной цены (-100): " << ex.what() << "\n";
    }

    return 0;
}
