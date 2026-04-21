# Лабораторная работа 4: Разработка классов с динамическим управлением памятью (`IntVector`)

**Выполнил:** Арчаков Магомед Адамович, группа ПИЖ-б-о-25-2(1), вариант 3

## Задание

Реализовать класс `IntVector` (динамический массив целых чисел) по **правилу трёх** с базовой и дополнительной функциональностью среднего уровня (вариант 3):
- Конструктор по умолчанию, параметризованный конструктор, конструктор копирования, деструктор, оператор присваивания `operator=`;
- Методы работы с памятью и элементами: `pushBack()`, `popBack()`, `isEmpty()`, `getSize()`, `getCapacity()`, `operator[]`, `insert()`, `remove()`, `clear()`, `reserve()`, `resize()`, `find()`, `print()`;
- Дополнительные методы варианта 3: `sum()` (сумма элементов) и `average()` (среднее арифметическое элементов с исключением для пустого вектора).

## Исходный код

### `src/IntVector.h`

```cpp
#ifndef ASD_SEM2_LAB04_INTVECTOR_H
#define ASD_SEM2_LAB04_INTVECTOR_H

class IntVector {
public:
    IntVector();
    explicit IntVector(int count, int value = 0);
    IntVector(const IntVector& other);
    ~IntVector();

    IntVector& operator=(const IntVector& other);

    int getSize() const;
    int getCapacity() const;
    bool isEmpty() const;

    int& operator[](int index);
    const int& operator[](int index) const;

    void reserve(int newCapacity);
    void resize(int newSize, int fillValue = 0);
    void pushBack(int value);
    void popBack();
    void insert(int index, int value);
    void remove(int index);
    void clear();

    int find(int value) const;
    long long sum() const;
    double average() const;
    void print() const;

private:
    int* data_;
    int size_;
    int capacity_;

    void ensureGrowth();
};

#endif
```

### `src/IntVector.cpp`

```cpp
#include "IntVector.h"

#include <iostream>
#include <stdexcept>

IntVector::IntVector() : data_(nullptr), size_(0), capacity_(0) {}

IntVector::IntVector(int count, int value) : data_(nullptr), size_(0), capacity_(0) {
    if (count < 0) {
        throw std::invalid_argument("Размер вектора не может быть отрицательным.");
    }
    if (count > 0) {
        data_ = new int[count];
        size_ = count;
        capacity_ = count;
        for (int i = 0; i < count; ++i) {
            data_[i] = value;
        }
    }
}

IntVector::IntVector(const IntVector& other)
    : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {
    if (capacity_ > 0) {
        data_ = new int[capacity_];
        for (int i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }
}

IntVector::~IntVector() {
    delete[] data_;
    data_ = nullptr;
}

IntVector& IntVector::operator=(const IntVector& other) {
    if (this != &other) {
        int* newData = nullptr;
        if (other.capacity_ > 0) {
            newData = new int[other.capacity_];
            for (int i = 0; i < other.size_; ++i) {
                newData[i] = other.data_[i];
            }
        }
        delete[] data_;
        data_ = newData;
        size_ = other.size_;
        capacity_ = other.capacity_;
    }
    return *this;
}

int IntVector::getSize() const {
    return size_;
}

int IntVector::getCapacity() const {
    return capacity_;
}

bool IntVector::isEmpty() const {
    return size_ == 0;
}

int& IntVector::operator[](int index) {
    if (index < 0 || index >= size_) {
        throw std::out_of_range("Индекс выходит за пределы вектора.");
    }
    return data_[index];
}

const int& IntVector::operator[](int index) const {
    if (index < 0 || index >= size_) {
        throw std::out_of_range("Индекс выходит за пределы вектора.");
    }
    return data_[index];
}

void IntVector::reserve(int newCapacity) {
    if (newCapacity <= capacity_) {
        return;
    }
    int* newData = new int[newCapacity];
    for (int i = 0; i < size_; ++i) {
        newData[i] = data_[i];
    }
    delete[] data_;
    data_ = newData;
    capacity_ = newCapacity;
}

void IntVector::ensureGrowth() {
    if (size_ == capacity_) {
        reserve(capacity_ == 0 ? 4 : capacity_ * 2);
    }
}

void IntVector::resize(int newSize, int fillValue) {
    if (newSize < 0) {
        throw std::invalid_argument("Новый размер не может быть отрицательным.");
    }
    if (newSize > capacity_) {
        reserve(newSize);
    }
    for (int i = size_; i < newSize; ++i) {
        data_[i] = fillValue;
    }
    size_ = newSize;
}

void IntVector::pushBack(int value) {
    ensureGrowth();
    data_[size_] = value;
    ++size_;
}

void IntVector::popBack() {
    if (isEmpty()) {
        throw std::underflow_error("Нельзя удалить элемент из пустого вектора.");
    }
    --size_;
}

void IntVector::insert(int index, int value) {
    if (index < 0 || index > size_) {
        throw std::out_of_range("Некорректный индекс для вставки.");
    }
    ensureGrowth();
    for (int i = size_; i > index; --i) {
        data_[i] = data_[i - 1];
    }
    data_[index] = value;
    ++size_;
}

void IntVector::remove(int index) {
    if (index < 0 || index >= size_) {
        throw std::out_of_range("Некорректный индекс для удаления.");
    }
    for (int i = index; i + 1 < size_; ++i) {
        data_[i] = data_[i + 1];
    }
    --size_;
}

void IntVector::clear() {
    size_ = 0;
}

int IntVector::find(int value) const {
    for (int i = 0; i < size_; ++i) {
        if (data_[i] == value) {
            return i;
        }
    }
    return -1;
}

long long IntVector::sum() const {
    long long total = 0;
    for (int i = 0; i < size_; ++i) {
        total += static_cast<long long>(data_[i]);
    }
    return total;
}

double IntVector::average() const {
    if (isEmpty()) {
        throw std::underflow_error("Нельзя вычислить среднее арифметическое пустого вектора.");
    }
    return static_cast<double>(sum()) / static_cast<double>(size_);
}

void IntVector::print() const {
    std::cout << "[";
    for (int i = 0; i < size_; ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << data_[i];
    }
    std::cout << "] (size=" << size_ << ", capacity=" << capacity_ << ")\n";
}
```

### `src/main.cpp`

```cpp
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
```

## Сборка и результаты запуска

```powershell
g++ -Wall -Wextra -Werror -std=c++17 src/IntVector.cpp src/main.cpp -o intvector.exe
.\intvector.exe
```

```text
=== Лабораторная работа 4, средний уровень (вариант 3): IntVector ===
1. Пустой вектор: isEmpty=да, [] (size=0, capacity=0)
2. После pushBack(10, 25, 30, 15, 40): [10, 25, 30, 15, 40] (size=5, capacity=8)
3. После insert(2, 99) и remove(4): [10, 25, 99, 30, 40] (size=5, capacity=8)
4. sum() = 204, average() = 40.80, find(99) = 2
5. Глубокое копирование (оригинал и измененная копия):
   vec:    [10, 25, 99, 30, 40] (size=5, capacity=8)
   copied: [-50, 25, 99, 30, 40] (size=5, capacity=8)
6. После operator=, popBack() и resize(6, 5): [10, 25, 99, 30, 5, 5] (size=6, capacity=8)
   assigned.sum() = 174, assigned.average() = 29.00
7. Проверка выхода за границы: Индекс выходит за пределы вектора.
8. После clear(): isEmpty=да, [] (size=0, capacity=8)
9. Проверка average() на пустом векторе: Нельзя вычислить среднее арифметическое пустого вектора.
```

## Ответы на контрольные вопросы

1. **Что такое динамическая память и чем она отличается от статической?**  
   Динамическая память (куча, heap) выделяется и освобождается во время выполнения программы вручную операторами `new`/`delete` или через умные указатели. Статическая и стековая память имеют фиксированный размер и управляются компилятором/стеком автоматически.

2. **Для чего используется оператор new[] и delete[]?**  
   `new[]` выделяет непрерывный блок памяти в куче под массив объектов, а `delete[]` корректно освобождает этот блок (вызывая деструкторы каждого элемента массива). Парное использование обязательно.

3. **Что такое «правило трёх» и почему оно важно для классов, управляющих ресурсами?**  
   Правило трёх гласит: если класс явно определяет хотя бы один из трёх специальных методов (деструктор, конструктор копирования, оператор присваивания копированием), он должен определить все три, чтобы избежать утечек памяти и двойного освобождения.

4. **В чём разница между конструктором копирования и оператором присваивания?**  
   Конструктор копирования создает новый объект как копию существующего (`IntVector b(a);`), тогда как оператор присваивания изменяет уже существующий объект (`b = a;`), поэтому он обязан сначала освободить старые ресурсы и защититься от самоприсваивания.

5. **Что произойдёт, если не реализовать конструктор копирования для класса с указателем?**  
   Компилятор сгенерирует побитовое (поверхностное) копирование: два объекта будут указывать на один и тот же массив `data_`. При выходе первого объекта из области видимости деструктор удалит память, второй объект получит висячий указатель, а его деструктор вызовет двойное освобождение (`double free`).

6. **Зачем нужен список инициализации? В каких случаях он обязателен?**  
   Список инициализации инициализирует поля до входа в тело конструктора напрямую, без повторного присваивания. Он обязателен для `const`-полей, ссылочных полей и членов-объектов классов без конструктора по умолчанию.

7. **Что такое this и для чего он используется в операторе присваивания?**  
   `this` - скрытый указатель на текущий экземпляр объекта. В `operator=` он используется для проверки самоприсваивания (`this != &other`) и возврата ссылки на текущий объект (`return *this;`) для поддержки цепочек `a = b = c`.

8. **Почему в операторе присваивания нужна проверка if (this != &other)?**  
   При самоприсваивании (`v = v;`) без этой проверки оператор мог бы удалить собственный буфер `data_` до копирования, что привело бы к потере данных и чтению освобожденной памяти.

9. **В каком порядке вызываются деструкторы для объектов, созданных в обратном порядке?**  
   В C++ локальные (автоматические) объекты в области видимости уничтожаются в порядке, строго обратном порядку их создания (принцип LIFO): последним созданный объект разрушается первым.

10. **Что такое «глубокое копирование» и чем оно отличается от «поверхностного»?**  
    Поверхностное копирование копирует только значения полей, включая сами адреса указателей. Глубокое копирование выделяет для копии собственный блок памяти в куче и поэлементно копирует содержимое массива.

11. **Для чего нужен метод reserve() и чем он отличается от resize()?**  
    `reserve(n)` увеличивает только выделенную емкость (`capacity_`), не меняя логическое количество элементов (`size_`). `resize(n)` изменяет именно количество элементов `size_`, при необходимости добавляя новые элементы со значением по умолчанию или отбрасывая лишние.

12. **Как организовать автоматическое расширение массива при добавлении элементов?**  
    При достижении `size_ == capacity_` выделяется новый буфер большего размера (обычно `capacity_ == 0 ? 4 : capacity_ * 2`), старые элементы копируются в него, прежний массив освобождается через `delete[]`, а `capacity_` обновляется. Это дает амортизированную сложность O(1) для `pushBack`.

13. **Что такое RAII (Resource Acquisition Is Initialization)?**  
    Идиома C++, при которой захват ресурса (динамической памяти, файла, мьютекса) выполняется в конструкторе объекта, а гарантированное освобождение - в его деструкторе, что исключает утечки при нормальном выходе и при исключениях.

14. **В каких случаях может возникнуть утечка памяти в классе IntVector?**  
    Если в деструкторе забыть вызвать `delete[] data_`, если не освободить старый буфер при перевыделении в `reserve()` или `operator=`, либо если допустить исключение после выделения памяти без её освобождения.

15. **Что такое const-методы и зачем они нужны?**  
    Методы с модификатором `const` после списка параметров обещают не менять состояние объекта; они позволяют вызывать методы (например, `getSize()`, `sum()`, `average()`) у константных объектов и ссылок `const IntVector&`.
