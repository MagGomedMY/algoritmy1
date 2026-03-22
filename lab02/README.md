# Лабораторная работа 2: Библиотека STL: контейнеры-последовательности (векторы), итераторы, алгоритмы

**Выполнил:** Арчаков Магомед Адамович, группа ПИЖ-б-о-25-2(1), вариант 3

## Задание

1. **Задание 1 (вариант 3):** Заполнить с клавиатуры вектор целых чисел размерности `n`. С помощью итераторов сформировать новый вектор, состоящий только из простых элементов исходного вектора. Вывести оба вектора и количество простых элементов в исходном векторе.
2. **Задание 2 (вариант 3):** Написать функцию `concat`, которая конкатенирует два вектора целых чисел. В объединенном векторе найти максимальный элемент, оканчивающийся в шестнадцатеричной системе счисления на `0F`, и подсчитать количество соседних пар элементов, в которых только одно число делится на 7, а сумма элементов пары делится на найденный максимальный элемент. Предусмотреть случай отсутствия элементов с окончанием `0F`.

## Исходный код

### Задание 1 (`src/vector_primes.cpp`)

```cpp
#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>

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

bool isPrime(int value) {
    if (value < 2) {
        return false;
    }
    if (value == 2) {
        return true;
    }
    if (value % 2 == 0) {
        return false;
    }
    for (int d = 3; d <= value / d; d += 2) {
        if (value % d == 0) {
            return false;
        }
    }
    return true;
}

void printVector(const std::string& label, const std::vector<int>& values) {
    std::cout << label << " [";
    for (std::vector<int>::const_iterator it = values.cbegin(); it != values.cend(); ++it) {
        if (it != values.cbegin()) {
            std::cout << ", ";
        }
        std::cout << *it;
    }
    std::cout << "]\n";
}

}  // namespace

int main() {
    initConsole();

    std::cout << "=== Лабораторная работа 2, задание 1 (вариант 3): фильтрация простых чисел ===\n";
    int n = 0;
    std::cout << "Введите количество элементов n: ";
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Ошибка: n должно быть положительным целым числом.\n";
        return 1;
    }

    std::vector<int> numbers(static_cast<std::size_t>(n));
    std::cout << "Введите " << n << " целых чисел: ";
    for (std::vector<int>::iterator it = numbers.begin(); it != numbers.end(); ++it) {
        if (!(std::cin >> *it)) {
            std::cerr << "Ошибка чтения элемента массива.\n";
            return 1;
        }
    }

    std::vector<int> primes;
    for (std::vector<int>::const_iterator it = numbers.cbegin(); it != numbers.cend(); ++it) {
        if (isPrime(*it)) {
            primes.push_back(*it);
        }
    }

    printVector("Исходный вектор:", numbers);
    printVector("Вектор простых чисел:", primes);
    std::cout << "Количество простых элементов в исходном векторе: " << primes.size() << "\n";

    return 0;
}
```

### Задание 2 (`src/vector_concat_pairs.cpp`)

```cpp
#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <vector>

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

std::vector<int> concat(const std::vector<int>& first, const std::vector<int>& second) {
    std::vector<int> merged;
    merged.reserve(first.size() + second.size());
    std::copy(first.cbegin(), first.cend(), std::back_inserter(merged));
    std::copy(second.cbegin(), second.cend(), std::back_inserter(merged));
    return merged;
}

bool endsWithHex0F(int value) {
    const long long absVal = std::llabs(static_cast<long long>(value));
    return (absVal & 0xFFLL) == 0x0FLL;
}

void printVector(const std::string& label, const std::vector<int>& values) {
    std::cout << label << " [";
    for (std::vector<int>::const_iterator it = values.cbegin(); it != values.cend(); ++it) {
        if (it != values.cbegin()) {
            std::cout << ", ";
        }
        std::cout << *it;
    }
    std::cout << "]\n";
}

bool readVector(const std::string& prompt, std::vector<int>& out) {
    int count = 0;
    std::cout << prompt;
    if (!(std::cin >> count) || count < 0) {
        return false;
    }
    out.resize(static_cast<std::size_t>(count));
    if (count > 0) {
        std::cout << "Введите " << count << " целых чисел: ";
        for (std::vector<int>::iterator it = out.begin(); it != out.end(); ++it) {
            if (!(std::cin >> *it)) {
                return false;
            }
        }
    }
    return true;
}

}  // namespace

int main() {
    initConsole();

    std::cout << "=== Лабораторная работа 2, задание 2 (вариант 3): concat и анализ пар ===\n";

    std::vector<int> first;
    std::vector<int> second;
    if (!readVector("Размер первого вектора: ", first) ||
        !readVector("Размер второго вектора: ", second)) {
        std::cerr << "Ошибка ввода данных вектора.\n";
        return 1;
    }

    const std::vector<int> combined = concat(first, second);
    printVector("Первый вектор:", first);
    printVector("Второй вектор:", second);
    printVector("Объединенный вектор:", combined);

    bool hasHex0F = false;
    int maxHex0F = 0;
    for (std::vector<int>::const_iterator it = combined.cbegin(); it != combined.cend(); ++it) {
        if (endsWithHex0F(*it)) {
            if (!hasHex0F || *it > maxHex0F) {
                maxHex0F = *it;
                hasHex0F = true;
            }
        }
    }

    if (!hasHex0F) {
        std::cout << "Элементы, оканчивающиеся на 0F в шестнадцатеричной записи, не найдены.\n";
        std::cout << "Количество подходящих соседних пар: 0\n";
        return 0;
    }

    std::cout << "Максимальный элемент, оканчивающийся на 0F (hex): " << maxHex0F
              << " (0x" << std::hex << std::uppercase << maxHex0F << std::dec << ")\n";

    std::size_t pairCount = 0;
    for (std::size_t i = 0; i + 1 < combined.size(); ++i) {
        const int a = combined[i];
        const int b = combined[i + 1];
        const bool aDiv7 = (a % 7 == 0);
        const bool bDiv7 = (b % 7 == 0);
        const long long sum = static_cast<long long>(a) + static_cast<long long>(b);
        if ((aDiv7 != bDiv7) && (sum % maxHex0F == 0)) {
            ++pairCount;
            std::cout << "  Найдена пара (" << a << ", " << b << "), сумма = " << sum << "\n";
        }
    }

    std::cout << "Количество соседних пар по условию: " << pairCount << "\n";
    return 0;
}
```

## Сборка и результаты запуска

```powershell
g++ -Wall -Wextra -Werror -std=c++17 src/vector_primes.cpp -o vector_primes.exe
g++ -Wall -Wextra -Werror -std=c++17 src/vector_concat_pairs.cpp -o vector_concat_pairs.exe
```

### Вывод задания 1 (`10 -3 0 1 2 3 4 5 11 15 17`)

```text
=== Лабораторная работа 2, задание 1 (вариант 3): фильтрация простых чисел ===
Введите количество элементов n: Введите 10 целых чисел: Исходный вектор: [-3, 0, 1, 2, 3, 4, 5, 11, 15, 17]
Вектор простых чисел: [2, 3, 5, 11, 17]
Количество простых элементов в исходном векторе: 5
```

### Вывод задания 2 (`5 15 7 264 14 528 4 271 7 21 535`)

```text
=== Лабораторная работа 2, задание 2 (вариант 3): concat и анализ пар ===
Размер первого вектора: Введите 5 целых чисел: Размер второго вектора: Введите 4 целых чисел: Первый вектор: [15, 7, 264, 14, 528]
Второй вектор: [271, 7, 21, 535]
Объединенный вектор: [15, 7, 264, 14, 528, 271, 7, 21, 535]
Максимальный элемент, оканчивающийся на 0F (hex): 271 (0x10F)
  Найдена пара (7, 264), сумма = 271
  Найдена пара (14, 528), сумма = 542
Количество соседних пар по условию: 2
```

## Ответы на контрольные вопросы

1. **Какой заголовочный файл нужно подключить, чтобы использовать vector?**  
   Необходимо подключить стандартный заголовочный файл `<vector>`.

2. **Как определить и инициализировать переменную типа vector?**  
   Возможны разные способы:
   - пустой вектор: `std::vector<int> v;`;
   - размер `n` с элементами по умолчанию (0): `std::vector<int> v(n);`;
   - размер `n` со значением `x`: `std::vector<int> v(n, x);`;
   - список инициализации: `std::vector<int> v = {1, 2, 3};`;
   - копия другого вектора или диапазона: `std::vector<int> v2(v1);` или `std::vector<int> v2(first, last);`.

3. **Как изменить число элементов в векторе?**  
   Используется метод `resize(new_size)` (или `resize(new_size, value)`), который увеличивает или уменьшает размер контейнера. Метод `clear()` удаляет все элементы, делая размер равным 0.

4. **Как добавить элемент в конец вектора?**  
   С помощью метода `push_back(value)` (либо `emplace_back(...)` для конструирования на месте).

5. **Как узнать число элементов вектора?**  
   С помощью метода `size()`.

6. **Как определить переменную, содержащую матрицу?**  
   Как вектор векторов: `std::vector<std::vector<int>> matrix(rows, std::vector<int>(cols, 0));`.

7. **Что такое итератор?**  
   Итератор - это объект, который предоставляет унифицированный доступ к элементам контейнера и перемещение по ним подобно указателю.

8. **Как определить переменную типа итератор?**  
   Например: `std::vector<int>::iterator it;` или `std::vector<int>::const_iterator cit;` (начиная с C++11 удобно использовать `auto it = v.begin();`).

9. **Что можно делать с итераторами вектора?**  
   Итераторы вектора относятся к категории итераторов произвольного доступа (`RandomAccessIterator`): их можно разыменовывать (`*it`), смещать вперед и назад (`++it`, `--it`, `it + n`, `it - n`), вычитать (`it2 - it1`), сравнивать (`==`, `!=`, `<`, `>`), обращаться по смещению (`it[k]`).

10. **Какие итераторы и как можно получить по переменной типа вектор?**  
    - `v.begin()`, `v.end()` - прямые изменяемые итераторы;
    - `v.cbegin()`, `v.cend()` - прямые константные итераторы;
    - `v.rbegin()`, `v.rend()` - обратные изменяемые итераторы;
    - `v.crbegin()`, `v.crend()` - обратные константные итераторы.

11. **Как вставить элемент в заданную позицию вектора?**  
    С помощью метода `insert(pos, value)`, где `pos` - итератор позиции вставки (или `insert(pos, first, last)` для диапазона).

12. **Как удалить из вектора элемент в заданной позиции или диапазоне?**  
    С помощью метода `erase(pos)` для одного элемента или `erase(first, last)` для полуинтервала `[first, last)`.

13. **Как удалить из вектора элементы с заданным значением, или по определенному условию?**  
    Применяется идиома erase-remove из `<algorithm>`:
    - по значению: `v.erase(std::remove(v.begin(), v.end(), value), v.end());`;
    - по предикату: `v.erase(std::remove_if(v.begin(), v.end(), pred), v.end());`.

14. **Как перебрать подряд все элементы вектора?**  
    Циклом по индексам (`for (std::size_t i = 0; i < v.size(); ++i)`), с помощью итераторов (`for (auto it = v.begin(); it != v.end(); ++it)`), либо циклом `range-based for` (`for (const auto& x : v)`).

15. **Что можно делать с помощью алгоритма copy?**  
    Алгоритм `std::copy(first, last, d_first)` копирует элементы диапазона `[first, last)` в другую область или контейнер (в том числе в поток вывода через `std::ostream_iterator` или в пустой вектор через `std::back_inserter`).

16. **Что можно делать с помощью алгоритма find?**  
    Алгоритм `std::find(first, last, value)` выполняет линейный поиск первого элемента, равного `value`, в диапазоне `[first, last)` и возвращает итератор на него (или `last`, если элемент не найден).

17. **Как перезаписать содержимое вектора элементами из указанного диапазона?**  
    Использовать метод `v.assign(first, last)`.

18. **Как написать шаблонную функцию, перебирающую все элементы любого вектора, т. е. вектора из элементов любого типа?**  
    ```cpp
    template <typename T>
    void printAnyVector(const std::vector<T>& items) {
        for (typename std::vector<T>::const_iterator it = items.cbegin(); it != items.cend(); ++it) {
            std::cout << *it << " ";
        }
        std::cout << "\n";
    }
    ```
