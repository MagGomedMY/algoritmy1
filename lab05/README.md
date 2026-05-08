# Лабораторная работа 5: Перегрузка операторов и дружественные функции

**Выполнил:** Арчаков Магомед Адамович, группа ПИЖ-б-о-25-2(1), вариант 3

## Задание

1. **Базовый уровень (вариант 3):** Реализовать класс `Fraction` (смешанная дробь: целая часть, числитель, знаменатель) с конструкторами, деструктором, геттерами и сеттерами (проверка ненулевого знаменателя), нормализацией и сокращением смешанного числа, дружественными операторами ввода/вывода `>>`, `<<`, операторами сравнения `==`, `!=` и арифметическими операторами `+`, `-`, `*`, `/`.
2. **Средний уровень (вариант 3):** Реализовать класс `Vector2D` с полным набором перегруженных операторов (`<<`, `>>`, `+`, `-`, `*` со скаляром в обоих порядках, `/`, `+=`, `-=`, `*=`, `/=`, `==`, `!=`, `<`, `>`, `<=`, `>=` по длине, префиксный и постфиксный `++` и `--`, функтор `operator()`), а также дополнительными операциями варианта 3: скалярное (`dot`) и векторное (`cross`) произведения.

## Исходный код

### Базовый уровень: класс `Fraction`

#### `src/Fraction.h`

```cpp
#ifndef ASD_SEM2_LAB05_FRACTION_H
#define ASD_SEM2_LAB05_FRACTION_H

#include <iostream>

class Fraction {
public:
    Fraction();
    Fraction(int whole, int numerator, int denominator);
    Fraction(int numerator, int denominator);
    Fraction(const Fraction& other);
    ~Fraction();

    int getWhole() const;
    int getNumerator() const;
    int getDenominator() const;

    void setFraction(int whole, int numerator, int denominator);
    double toDouble() const;

    Fraction operator+(const Fraction& other) const;
    Fraction operator-(const Fraction& other) const;
    Fraction operator*(const Fraction& other) const;
    Fraction operator/(const Fraction& other) const;

    bool operator==(const Fraction& other) const;
    bool operator!=(const Fraction& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Fraction& frac);
    friend std::istream& operator>>(std::istream& is, Fraction& frac);

private:
    int whole_;
    int numerator_;
    int denominator_;

    long long toImproperNumerator() const;
    void normalizeFromImproper(long long num, long long den);
};

#endif
```

#### `src/Fraction.cpp`

```cpp
#include "Fraction.h"

#include <cstdlib>
#include <numeric>
#include <stdexcept>

namespace {

long long gcdLong(long long a, long long b) {
    a = std::llabs(a);
    b = std::llabs(b);
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a == 0 ? 1 : a;
}

}  // namespace

Fraction::Fraction() : whole_(0), numerator_(0), denominator_(1) {}

Fraction::Fraction(int whole, int numerator, int denominator)
    : whole_(0), numerator_(0), denominator_(1) {
    setFraction(whole, numerator, denominator);
}

Fraction::Fraction(int numerator, int denominator)
    : whole_(0), numerator_(0), denominator_(1) {
    setFraction(0, numerator, denominator);
}

Fraction::Fraction(const Fraction& other)
    : whole_(other.whole_),
      numerator_(other.numerator_),
      denominator_(other.denominator_) {}

Fraction::~Fraction() {}

int Fraction::getWhole() const {
    return whole_;
}

int Fraction::getNumerator() const {
    return numerator_;
}

int Fraction::getDenominator() const {
    return denominator_;
}

long long Fraction::toImproperNumerator() const {
    if (whole_ < 0) {
        return static_cast<long long>(whole_) * denominator_ - numerator_;
    }
    return static_cast<long long>(whole_) * denominator_ + numerator_;
}

void Fraction::normalizeFromImproper(long long num, long long den) {
    if (den == 0) {
        throw std::invalid_argument("Знаменатель дроби не может быть равен нулю.");
    }
    if (den < 0) {
        num = -num;
        den = -den;
    }
    if (num == 0) {
        whole_ = 0;
        numerator_ = 0;
        denominator_ = 1;
        return;
    }

    const long long divisor = gcdLong(num, den);
    num /= divisor;
    den /= divisor;

    whole_ = static_cast<int>(num / den);
    const long long rem = num % den;
    if (whole_ == 0) {
        numerator_ = static_cast<int>(rem);
    } else {
        numerator_ = static_cast<int>(std::llabs(rem));
    }
    denominator_ = static_cast<int>(den);
}

void Fraction::setFraction(int whole, int numerator, int denominator) {
    if (denominator == 0) {
        throw std::invalid_argument("Знаменатель дроби не может быть равен нулю.");
    }
    long long num = numerator;
    long long den = denominator;
    if (den < 0) {
        num = -num;
        den = -den;
    }
    long long improper = 0;
    if (whole < 0 && num > 0) {
        improper = static_cast<long long>(whole) * den - num;
    } else {
        improper = static_cast<long long>(whole) * den + num;
    }
    normalizeFromImproper(improper, den);
}

double Fraction::toDouble() const {
    return static_cast<double>(toImproperNumerator()) / static_cast<double>(denominator_);
}

Fraction Fraction::operator+(const Fraction& other) const {
    const long long num = toImproperNumerator() * other.denominator_ +
                          other.toImproperNumerator() * denominator_;
    const long long den = static_cast<long long>(denominator_) * other.denominator_;
    Fraction result;
    result.normalizeFromImproper(num, den);
    return result;
}

Fraction Fraction::operator-(const Fraction& other) const {
    const long long num = toImproperNumerator() * other.denominator_ -
                          other.toImproperNumerator() * denominator_;
    const long long den = static_cast<long long>(denominator_) * other.denominator_;
    Fraction result;
    result.normalizeFromImproper(num, den);
    return result;
}

Fraction Fraction::operator*(const Fraction& other) const {
    const long long num = toImproperNumerator() * other.toImproperNumerator();
    const long long den = static_cast<long long>(denominator_) * other.denominator_;
    Fraction result;
    result.normalizeFromImproper(num, den);
    return result;
}

Fraction Fraction::operator/(const Fraction& other) const {
    const long long rightNum = other.toImproperNumerator();
    if (rightNum == 0) {
        throw std::invalid_argument("Деление на нулевую дробь невозможно.");
    }
    const long long num = toImproperNumerator() * other.denominator_;
    const long long den = static_cast<long long>(denominator_) * rightNum;
    Fraction result;
    result.normalizeFromImproper(num, den);
    return result;
}

bool Fraction::operator==(const Fraction& other) const {
    return whole_ == other.whole_ &&
           numerator_ == other.numerator_ &&
           denominator_ == other.denominator_;
}

bool Fraction::operator!=(const Fraction& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Fraction& frac) {
    if (frac.numerator_ == 0) {
        os << frac.whole_;
    } else if (frac.whole_ == 0) {
        os << frac.numerator_ << "/" << frac.denominator_;
    } else {
        os << frac.whole_ << " " << frac.numerator_ << "/" << frac.denominator_;
    }
    return os;
}

std::istream& operator>>(std::istream& is, Fraction& frac) {
    int whole = 0;
    int numerator = 0;
    int denominator = 1;
    if (is >> whole >> numerator >> denominator) {
        frac.setFraction(whole, numerator, denominator);
    }
    return is;
}
```

#### `src/main_fraction.cpp`

```cpp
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
```

### Средний уровень: класс `Vector2D`

#### `src/Vector2D.h`

```cpp
#ifndef ASD_SEM2_LAB05_VECTOR2D_H
#define ASD_SEM2_LAB05_VECTOR2D_H

#include <iostream>

class Vector2D {
public:
    Vector2D();
    Vector2D(double x, double y);
    Vector2D(const Vector2D& other);
    ~Vector2D();

    double getX() const;
    double getY() const;
    void setX(double x);
    void setY(double y);

    double length() const;
    double dot(const Vector2D& other) const;
    double cross(const Vector2D& other) const;

    Vector2D operator+(const Vector2D& other) const;
    Vector2D operator-(const Vector2D& other) const;
    Vector2D operator*(double scalar) const;
    Vector2D operator/(double scalar) const;

    Vector2D& operator+=(const Vector2D& other);
    Vector2D& operator-=(const Vector2D& other);
    Vector2D& operator*=(double scalar);
    Vector2D& operator/=(double scalar);

    Vector2D& operator++();
    Vector2D operator++(int);
    Vector2D& operator--();
    Vector2D operator--(int);

    bool operator==(const Vector2D& other) const;
    bool operator!=(const Vector2D& other) const;
    bool operator<(const Vector2D& other) const;
    bool operator>(const Vector2D& other) const;
    bool operator<=(const Vector2D& other) const;
    bool operator>=(const Vector2D& other) const;

    double operator()() const;
    Vector2D operator()(double factor) const;

    friend Vector2D operator*(double scalar, const Vector2D& vec);
    friend std::ostream& operator<<(std::ostream& os, const Vector2D& vec);
    friend std::istream& operator>>(std::istream& is, Vector2D& vec);

private:
    double x_;
    double y_;
};

#endif
```

#### `src/Vector2D.cpp`

```cpp
#include "Vector2D.h"

#include <cmath>
#include <iomanip>
#include <stdexcept>

namespace {
constexpr double kEps = 1e-9;
}

Vector2D::Vector2D() : x_(0.0), y_(0.0) {}

Vector2D::Vector2D(double x, double y) : x_(x), y_(y) {}

Vector2D::Vector2D(const Vector2D& other) : x_(other.x_), y_(other.y_) {}

Vector2D::~Vector2D() {}

double Vector2D::getX() const {
    return x_;
}

double Vector2D::getY() const {
    return y_;
}

void Vector2D::setX(double x) {
    x_ = x;
}

void Vector2D::setY(double y) {
    y_ = y;
}

double Vector2D::length() const {
    return std::hypot(x_, y_);
}

double Vector2D::dot(const Vector2D& other) const {
    return x_ * other.x_ + y_ * other.y_;
}

double Vector2D::cross(const Vector2D& other) const {
    return x_ * other.y_ - y_ * other.x_;
}

Vector2D Vector2D::operator+(const Vector2D& other) const {
    return Vector2D(x_ + other.x_, y_ + other.y_);
}

Vector2D Vector2D::operator-(const Vector2D& other) const {
    return Vector2D(x_ - other.x_, y_ - other.y_);
}

Vector2D Vector2D::operator*(double scalar) const {
    return Vector2D(x_ * scalar, y_ * scalar);
}

Vector2D Vector2D::operator/(double scalar) const {
    if (std::fabs(scalar) < kEps) {
        throw std::invalid_argument("Деление вектора на ноль невозможно.");
    }
    return Vector2D(x_ / scalar, y_ / scalar);
}

Vector2D& Vector2D::operator+=(const Vector2D& other) {
    x_ += other.x_;
    y_ += other.y_;
    return *this;
}

Vector2D& Vector2D::operator-=(const Vector2D& other) {
    x_ -= other.x_;
    y_ -= other.y_;
    return *this;
}

Vector2D& Vector2D::operator*=(double scalar) {
    x_ *= scalar;
    y_ *= scalar;
    return *this;
}

Vector2D& Vector2D::operator/=(double scalar) {
    if (std::fabs(scalar) < kEps) {
        throw std::invalid_argument("Деление вектора на ноль невозможно.");
    }
    x_ /= scalar;
    y_ /= scalar;
    return *this;
}

Vector2D& Vector2D::operator++() {
    ++x_;
    ++y_;
    return *this;
}

Vector2D Vector2D::operator++(int) {
    Vector2D previous(*this);
    ++(*this);
    return previous;
}

Vector2D& Vector2D::operator--() {
    --x_;
    --y_;
    return *this;
}

Vector2D Vector2D::operator--(int) {
    Vector2D previous(*this);
    --(*this);
    return previous;
}

bool Vector2D::operator==(const Vector2D& other) const {
    return std::fabs(x_ - other.x_) < kEps && std::fabs(y_ - other.y_) < kEps;
}

bool Vector2D::operator!=(const Vector2D& other) const {
    return !(*this == other);
}

bool Vector2D::operator<(const Vector2D& other) const {
    return length() + kEps < other.length();
}

bool Vector2D::operator>(const Vector2D& other) const {
    return other < *this;
}

bool Vector2D::operator<=(const Vector2D& other) const {
    return !(other < *this);
}

bool Vector2D::operator>=(const Vector2D& other) const {
    return !(*this < other);
}

double Vector2D::operator()() const {
    return length();
}

Vector2D Vector2D::operator()(double factor) const {
    return Vector2D(x_ * factor, y_ * factor);
}

Vector2D operator*(double scalar, const Vector2D& vec) {
    return Vector2D(scalar * vec.x_, scalar * vec.y_);
}

std::ostream& operator<<(std::ostream& os, const Vector2D& vec) {
    os << "(" << vec.x_ << ", " << vec.y_ << ")";
    return os;
}

std::istream& operator>>(std::istream& is, Vector2D& vec) {
    double x = 0.0;
    double y = 0.0;
    if (is >> x >> y) {
        vec.x_ = x;
        vec.y_ = y;
    }
    return is;
}
```

#### `src/main_vector2d.cpp`

```cpp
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
```

## Сборка и результаты запуска

```powershell
g++ -Wall -Wextra -Werror -std=c++17 src/Fraction.cpp src/main_fraction.cpp -o fraction.exe
g++ -Wall -Wextra -Werror -std=c++17 src/Vector2D.cpp src/main_vector2d.cpp -o vector2d.exe
```

### Вывод `fraction.exe` (ввод: `-1 4 8`)

```text
=== Лабораторная работа 5, базовый уровень (вариант 3): Fraction ===
f1 (из 1 6/8) = 1 3/4
f2 (из 0 7/4) = 1 3/4
f3 (из -2 1/3) = -2 1/3
f1 == f2: да, f1 != f3: да, f1 == f4 (копия): да
f1 + f3 = -7/12
f1 - f3 = 4 1/12
f1 * f3 = -4 1/12
f1 / f3 = -3/4
Введите дробь (целая_часть числитель знаменатель): Введенная нормализованная дробь: -1 1/2 (десятичное значение: -1.5)
Проверка деления на 0: Деление на нулевую дробь невозможно.
```

### Вывод `vector2d.exe` (ввод: `4 -3`)

```text
=== Лабораторная работа 5, средний уровень (вариант 3): Vector2D ===
v1 = (3.00, 4.00), длина v1() = 5.00
v2 = (1.00, 2.00), длина v2() = 2.24
v1 + v2 = (4.00, 6.00), v1 - v2 = (2.00, 2.00)
2.5 * v2 = (2.50, 5.00), v1 / 2 = (1.50, 2.00)
Функтор v2(3.0) = (3.00, 6.00)
Скалярное произведение (v1 dot v2) = 11.00
Векторное произведение (v1 cross v2) = 2.00
Сравнение по длине: v1 > v2 -> да, v1 == v2 -> нет
Постфиксный v3++ = (1.00, 2.00), после него v3 = (2.00, 3.00)
Префиксный ++v3 = (3.00, 4.00)
После v3 += (2, -1) и v3 *= 2: (10.00, 6.00)
Введите координаты вектора (x y): Пользовательский вектор: (4.00, -3.00), длина = 5.00, v1 dot userVec = 0.00, v1 cross userVec = -25.00
Проверка деления на 0: Деление вектора на ноль невозможно.
```

## Ответы на контрольные вопросы

1. **Что такое перегрузка операторов и зачем она нужна?**  
   Перегрузка операторов позволяет задать собственное поведение стандартных операторов (`+`, `-`, `==`, `<<` и др.) для пользовательских типов, делая код таким же выразительным и лаконичным, как работа со встроенными типами.

2. **Какие операторы нельзя перегружать в C++?**  
   Нельзя перегружать: `::` (разрешение области видимости), `.` (доступ к члену), `.*` (доступ к члену через указатель), `?:` (тернарный оператор), `sizeof`, `typeid`, `alignof` и операторы приведения `static_cast`/`dynamic_cast`.

3. **В чём разница между перегрузкой оператора как метода класса и как дружественной функции?**  
   У метода класса левый операнд всегда неявный (`*this`), поэтому бинарный оператор-метод принимает 1 явный параметр. Дружественная функция не является членом класса и принимает оба операнда явно, что позволяет преобразовывать и левый операнд (например, `2.5 * vec`).

4. **Для каких операторов предпочтительнее использовать дружественные функции?**  
   Для потоковых операторов `<<` и `>>` (где левый операнд `std::ostream`/`std::istream`), а также для симметричных бинарных операторов, допускающих смешанные типы операндов слева (например, `scalar * vector`).

5. **Как перегрузить префиксный и постфиксный инкремент? Чем они отличаются?**  
   Префиксный (`T& operator++()`) не имеет параметров, изменяет объект и возвращает ссылку `*this`. Постфиксный (`T operator++(int)`) принимает фиктивный безымянный параметр `int`, сохраняет старую копию, изменяет текущий объект и возвращает сохраненное значение до изменения.

6. **Почему операторы `<<` и `>>` нельзя перегрузить как методы класса?**  
   Если объявить `operator<<` методом нашего класса, то левым операндом должен был бы быть сам объект (`vec << std::cout`), а не поток `std::cout << vec`. Так как стандартные классы `std::ostream` и `std::istream` изменять нельзя, операторы перегружают внешними дружественными функциями.

7. **Что такое дружественная функция? Каковы её особенности?**  
   Функция, объявленная внутри класса с ключевым словом `friend`. Она не является методом класса (не имеет указателя `this` и не наследуется), но получает полный доступ к `private`- и `protected`-членам этого класса.

8. **В каких случаях стоит использовать дружественные классы?**  
   Когда два тесно связанных класса должны работать с внутренним представлением друг друга без раскрытия этих деталей публично (например, класс контейнера и его класс итератора).

9. **Что такое оператор преобразования типа? Как его перегрузить?**  
   Специальный метод `operator TargetType() const`, позволяющий преобразовывать объект класса к другому типу (например, `explicit operator double() const { return toDouble(); }`).

10. **Как перегрузить оператор `[]` для доступа к элементам?**  
    Обычно определяются две перегрузки: неконстантная `T& operator[](int index)` для чтения и записи, и константная `const T& operator[](int index) const` для работы с `const`-объектами.

11. **Что такое функтор? Как перегрузить оператор `()`?**  
    Функтор (функциональный объект) - объект класса, который можно вызывать как функцию за счет перегрузки метода `operator()(...)` с нужным списком аргументов и типом возвращаемого значения.

12. **Как перегрузить оператор `new` и `delete`?**  
    Объявляются функции `void* operator new(std::size_t size)` и `void operator delete(void* ptr) noexcept` (глобально или как статические члены класса) для нестандартного выделения памяти, например пулами объектов или профилирования аллокаций.

13. **Какие проблемы возникают при перегрузке операторов `&&`, `||` и `,`?**  
    Перегруженные `&&` и `||` становятся обычными вызовами функций: теряется ленивое вычисление (short-circuit evaluation) и гарантированный порядок вычисления слева направо (включая запятую `,`), из-за чего логика кода может стать неочевидной.

14. **Что такое "правило трёх" в контексте перегрузки операторов?**  
    Если класс управляет динамическим ресурсом, кроме конструктора копирования и деструктора обязательно требуется корректно перегрузить оператор присваивания `operator=` с проверкой самоприсваивания `this != &other` и глубоким копированием.

15. **Как перегрузить оператор `->`? Когда это может понадобиться?**  
    Унарный метод `T* operator->()` (и `const`-версия) возвращает указатель (или объект с собственным `operator->`). Используется при реализации умных указателей (`unique_ptr`, `shared_ptr`) и итераторов для доступа к членам хранимого объекта.
