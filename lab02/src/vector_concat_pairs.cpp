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
