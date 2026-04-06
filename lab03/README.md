# Лабораторная работа 3: Инкапсуляция, конструкторы и деструкторы в простых классах

**Выполнил:** Арчаков Магомед Адамович, группа ПИЖ-б-о-25-2(1), вариант 3

## Задание

1. **Базовый уровень (вариант 3):** Реализовать класс `Product` с закрытыми полями цены и количества товара, методом вычисления общей стоимости, конструкторами (по умолчанию, с параметрами, копирования), деструктором, геттерами и сеттерами с проверкой корректности, а также методом формирования информационной строки.
2. **Средний уровень (вариант 3):** Реализовать класс `Date3` с закрытыми полями дня, месяца и года, конструкторами, деструктором, календарной проверкой корректности в сеттерах, методом определения совпадения номера месяца с числом месяца и методом увеличения даты на 1 месяц. Продемонстрировать работу с объектами с константными значениями и значениями, введенными с клавиатуры.

## Исходный код

### Базовый уровень: класс `Product`

#### `src/Product.h`

```cpp
#ifndef ASD_SEM2_LAB03_PRODUCT_H
#define ASD_SEM2_LAB03_PRODUCT_H

#include <string>

class Product {
public:
    Product();
    Product(double price, int quantity);
    Product(const Product& other);
    ~Product();

    double getPrice() const;
    int getQuantity() const;

    void setPrice(double price);
    void setQuantity(int quantity);

    double getTotalCost() const;
    std::string toString() const;

private:
    double price_;
    int quantity_;
};

#endif
```

#### `src/Product.cpp`

```cpp
#include "Product.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

Product::Product() : price_(0.0), quantity_(0) {}

Product::Product(double price, int quantity) : price_(0.0), quantity_(0) {
    setPrice(price);
    setQuantity(quantity);
}

Product::Product(const Product& other)
    : price_(other.price_), quantity_(other.quantity_) {}

Product::~Product() {
    std::cout << "[~Product] Освобождение объекта (цена=" << price_
              << ", количество=" << quantity_ << ")\n";
}

double Product::getPrice() const {
    return price_;
}

int Product::getQuantity() const {
    return quantity_;
}

void Product::setPrice(double price) {
    if (price < 0.0) {
        throw std::invalid_argument("Цена товара не может быть отрицательной.");
    }
    price_ = price;
}

void Product::setQuantity(int quantity) {
    if (quantity < 0) {
        throw std::invalid_argument("Количество товара не может быть отрицательным.");
    }
    quantity_ = quantity;
}

double Product::getTotalCost() const {
    return price_ * static_cast<double>(quantity_);
}

std::string Product::toString() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << "Product{цена=" << price_
        << " руб., количество=" << quantity_
        << " шт., общая стоимость=" << getTotalCost() << " руб.}";
    return oss.str();
}
```

#### `src/main_product.cpp`

```cpp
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
```

### Средний уровень: класс `Date3`

#### `src/Date3.h`

```cpp
#ifndef ASD_SEM2_LAB03_DATE3_H
#define ASD_SEM2_LAB03_DATE3_H

#include <string>

class Date3 {
public:
    Date3();
    Date3(int day, int month, int year);
    Date3(const Date3& other);
    ~Date3();

    int getDay() const;
    int getMonth() const;
    int getYear() const;

    void setDate(int day, int month, int year);
    void setDay(int day);
    void setMonth(int month);
    void setYear(int year);

    bool isDayEqualMonth() const;
    void addOneMonth();
    std::string toString() const;

    static bool isLeapYear(int year);
    static int daysInMonth(int month, int year);

private:
    int day_;
    int month_;
    int year_;

    static void validateDate(int day, int month, int year);
};

#endif
```

#### `src/Date3.cpp`

```cpp
#include "Date3.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

bool Date3::isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int Date3::daysInMonth(int month, int year) {
    switch (month) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return isLeapYear(year) ? 29 : 28;
        default:
            return 0;
    }
}

void Date3::validateDate(int day, int month, int year) {
    if (year <= 0) {
        throw std::invalid_argument("Год должен быть положительным целым числом.");
    }
    if (month < 1 || month > 12) {
        throw std::invalid_argument("Месяц должен быть в диапазоне от 1 до 12.");
    }
    const int maxDay = daysInMonth(month, year);
    if (day < 1 || day > maxDay) {
        throw std::invalid_argument("Некорректный день для указанного месяца и года.");
    }
}

Date3::Date3() : day_(1), month_(1), year_(2026) {}

Date3::Date3(int day, int month, int year) : day_(1), month_(1), year_(2026) {
    setDate(day, month, year);
}

Date3::Date3(const Date3& other)
    : day_(other.day_), month_(other.month_), year_(other.year_) {}

Date3::~Date3() {
    std::cout << "[~Date3] Уничтожение даты " << toString() << "\n";
}

int Date3::getDay() const {
    return day_;
}

int Date3::getMonth() const {
    return month_;
}

int Date3::getYear() const {
    return year_;
}

void Date3::setDate(int day, int month, int year) {
    validateDate(day, month, year);
    day_ = day;
    month_ = month;
    year_ = year;
}

void Date3::setDay(int day) {
    setDate(day, month_, year_);
}

void Date3::setMonth(int month) {
    setDate(day_, month, year_);
}

void Date3::setYear(int year) {
    setDate(day_, month_, year);
}

bool Date3::isDayEqualMonth() const {
    return day_ == month_;
}

void Date3::addOneMonth() {
    if (month_ == 12) {
        month_ = 1;
        ++year_;
    } else {
        ++month_;
    }
    const int maxDay = daysInMonth(month_, year_);
    if (day_ > maxDay) {
        day_ = maxDay;
    }
}

std::string Date3::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << day_ << "."
        << std::setw(2) << month_ << "."
        << std::setw(4) << year_;
    return oss.str();
}
```

#### `src/main_date3.cpp`

```cpp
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
```

## Сборка и результаты запуска

```powershell
g++ -Wall -Wextra -Werror -std=c++17 src/Product.cpp src/main_product.cpp -o product.exe
g++ -Wall -Wextra -Werror -std=c++17 src/Date3.cpp src/main_date3.cpp -o date3.exe
```

### Вывод `product.exe` (ввод: `1290.75 3`)

```text
=== Лабораторная работа 3, базовый уровень (вариант 3): Product ===
1. Конструктор по умолчанию: Product{цена=0.00 руб., количество=0 шт., общая стоимость=0.00 руб.}
2. Параметризованный конструктор: Product{цена=3490.50 руб., количество=4 шт., общая стоимость=13962.00 руб.}
3. Копия после изменения количества: Product{цена=3490.50 руб., количество=6 шт., общая стоимость=20943.00 руб.}
Введите цену и количество товара: 4. Введенный объект: Product{цена=1290.75 руб., количество=3 шт., общая стоимость=3872.25 руб.}
[~Product] Освобождение объекта (цена=1290.75, количество=3)
5. Проверка некорректной цены (-100): Цена товара не может быть отрицательной.
[~Product] Освобождение объекта (цена=3490.5, количество=6)
[~Product] Освобождение объекта (цена=3490.5, количество=4)
[~Product] Освобождение объекта (цена=0, количество=0)
```

### Вывод `date3.exe` (ввод: `12 12 2025`)

```text
=== Лабораторная работа 3, средний уровень (вариант 3): Date3 ===
1. Дата по умолчанию: 01.01.2026 | день == месяц: да
  После увеличения на 1 месяц: 01.02.2026
[~Date3] Уничтожение даты 01.02.2026
2. Константная дата (совпадение дня и месяца): 05.05.2026 | день == месяц: да
  После увеличения на 1 месяц: 05.06.2026
[~Date3] Уничтожение даты 05.06.2026
3. Переход 31.01.2024 на февраль високосного года: 31.01.2024 | день == месяц: нет
  После увеличения на 1 месяц: 29.02.2024
[~Date3] Уничтожение даты 29.02.2024
4. Переход через конец года: 20.12.2026 | день == месяц: нет
  После увеличения на 1 месяц: 20.01.2027
[~Date3] Уничтожение даты 20.01.2027
Введите дату (день месяц год): 5. Пользовательская дата: 12.12.2025 | день == месяц: да
  После увеличения на 1 месяц: 12.01.2026
[~Date3] Уничтожение даты 12.01.2026
[~Date3] Уничтожение даты 12.12.2025
6. Проверка 29.02.2025: Некорректный день для указанного месяца и года.
[~Date3] Уничтожение даты 20.12.2026
[~Date3] Уничтожение даты 31.01.2024
[~Date3] Уничтожение даты 05.05.2026
[~Date3] Уничтожение даты 01.01.2026
```

## Ответы на контрольные вопросы

1. **Что такое класс? Чем класс отличается от объекта?**  
   Класс - это пользовательский тип данных (шаблон или чертеж), объединяющий поля и методы работы с ними. Объект - это конкретный экземпляр класса, созданный в памяти на основе этого описания.

2. **Для чего нужны спецификаторы доступа public и private?**  
   `public` открывает доступ к членам класса из любого внешнего кода (интерфейс класса). `private` разрешает обращение только методам самого класса и дружественным функциям, защищая внутреннее состояние.

3. **В чём суть инкапсуляции?**  
   Инкапсуляция объединяет данные и методы их обработки в одном классе и скрывает внутреннюю реализацию за контролируемым публичным интерфейсом, чтобы нельзя было нарушить инварианты объекта напрямую.

4. **Зачем нужны геттеры и сеттеры, если можно сделать поля открытыми?**  
   Геттеры и сеттеры позволяют контролировать чтение и запись: сеттер проверяет допустимость нового значения (например, запрещает отрицательную цену или 30 февраля), а геттер исключает случайное изменение поля снаружи. Кроме того, внутренняя структура полей может меняться без поломки внешнего кода.

5. **Что такое конструктор? Какие виды конструкторов существуют?**  
   Конструктор - специальный метод, автоматически вызываемый при создании объекта для инициализации его полей. Выделяют конструктор по умолчанию (без параметров), параметризованный конструктор, конструктор копирования и конструктор перемещения.

6. **Чем конструктор отличается от обычного метода?**  
   Имя конструктора совпадает с именем класса, у него нет возвращаемого типа (даже `void`), он вызывается автоматически при создании объекта и может использовать список инициализации.

7. **Для чего нужен деструктор? Когда он вызывается?**  
   Деструктор (`~ClassName()`) освобождает ресурсы, захваченные объектом, перед его уничтожением. Вызывается автоматически при выходе локального объекта из области видимости, удалении динамического объекта через `delete` или завершении программы для статических объектов.

8. **Что такое список инициализации и зачем он нужен?**  
   Список инициализации (`: field_(value)`) позволяет инициализировать поля класса напрямую до входа в тело конструктора, избегая лишнего присваивания; он обязателен для `const`-полей, ссылок и членов без конструктора по умолчанию.

9. **Что означает ключевое слово const после списка параметров метода?**  
   Модификатор `const` в конце заголовка метода гарантирует, что метод не изменяет поля объекта (указатель `this` внутри него имеет тип `const ClassName*`) и может вызываться для константных объектов.

10. **Почему поля класса рекомендуется делать закрытыми?**  
    Закрытые поля защищены от несогласованного изменения извне: весь контроль корректности сосредоточен внутри класса, что упрощает отладку и гарантирует сохранение допустимого состояния объекта.
