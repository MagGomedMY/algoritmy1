#include "Date3.h"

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

void inspectDate(const std::string& title, Date3 date) {
    std::cout << title << ": " << date.toString()
              << " | день == месяц: " << (date.isDayEqualMonth() ? "да" : "нет") << "\n";
    date.addOneMonth();
    std::cout << "  После увеличения на 1 месяц: " << date.toString() << "\n";
}

}  // namespace

int main() {
    initConsole();

    std::cout << "=== Лабораторная работа 3, средний уровень (вариант 3): Date3 ===\n";

    Date3 defaultDate;
    inspectDate("1. Дата по умолчанию", defaultDate);

    Date3 equalDate(5, 5, 2026);
    inspectDate("2. Константная дата (совпадение дня и месяца)", equalDate);

    Date3 endOfJan(31, 1, 2024);
    inspectDate("3. Переход 31.01.2024 на февраль високосного года", endOfJan);

    Date3 decDate(20, 12, 2026);
    inspectDate("4. Переход через конец года", decDate);

    int d = 0;
    int m = 0;
    int y = 0;
    std::cout << "Введите дату (день месяц год): ";
    if (std::cin >> d >> m >> y) {
        try {
            Date3 userDate(d, m, y);
            inspectDate("5. Пользовательская дата", userDate);
        } catch (const std::invalid_argument& ex) {
            std::cout << "Ошибка валидации даты: " << ex.what() << "\n";
        }
    }

    try {
        Date3 badDate(29, 2, 2025);
    } catch (const std::invalid_argument& ex) {
        std::cout << "6. Проверка 29.02.2025: " << ex.what() << "\n";
    }

    return 0;
}
