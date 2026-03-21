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
