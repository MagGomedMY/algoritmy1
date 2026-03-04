#include <cmath>
#include <fstream>
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

// Настраиваем кодировку UTF-8 в консоли Windows
static void initConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

static void printFileLines(const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        std::cerr << "Не удалось открыть файл: " << path << '\n';
        return;
    }
    std::string line;
    while (std::getline(in, line)) {
        std::cout << "  " << line << '\n';
    }
}

// Задание 1 (вар. 3): количество нулевых элементов и сумма отрицательных в файле a.txt
static void runTask1() {
    {
        std::ofstream out("a.txt");
        out << "3.5 -2.4 0.0 7.1 -1.6 0 -4.0 2.2\n";
    }

    std::ifstream in("a.txt");
    double x = 0.0;
    int zeroCount = 0;
    double negSum = 0.0;
    while (in >> x) {
        if (std::fabs(x) < 1e-12) {
            ++zeroCount;
        } else if (x < 0.0) {
            negSum += x;
        }
    }

    std::cout << "=== Задание 1 (a.txt) ===\n";
    std::cout << "Содержимое a.txt:\n";
    printFileLines("a.txt");
    std::cout << "Нулевых элементов: " << zeroCount << '\n';
    std::cout << "Сумма отрицательных: " << negSum << "\n\n";
}

// Задание 2 (вар. 3): суммарное количество нулевых элементов в a1.txt и a2.txt
static void runTask2() {
    {
        std::ofstream out1("a1.txt");
        out1 << "1.2 0.0 -3.4 0 5.5\n";
        std::ofstream out2("a2.txt");
        out2 << "0 -7.0 2.1 0.0 0\n";
    }

    auto countZeros = [](const std::string& file) {
        std::ifstream in(file);
        double val = 0.0;
        int cnt = 0;
        while (in >> val) {
            if (std::fabs(val) < 1e-12) {
                ++cnt;
            }
        }
        return cnt;
    };

    int z1 = countZeros("a1.txt");
    int z2 = countZeros("a2.txt");

    std::cout << "=== Задание 2 (a1.txt и a2.txt) ===\n";
    std::cout << "Содержимое a1.txt:\n";
    printFileLines("a1.txt");
    std::cout << "Содержимое a2.txt:\n";
    printFileLines("a2.txt");
    std::cout << "Нулей в a1.txt: " << z1 << ", в a2.txt: " << z2
              << ", всего: " << (z1 + z2) << "\n\n";
}

// Задание 3 (вар. 3): замена заданного символа на новый с записью в дополнительный файл
static void runTask3() {
    {
        std::ofstream out("text_src.txt");
        out << "Hello world!\n";
        out << "C++ file streams work nicely.\n";
    }

    char oldChar = 'o';
    char newChar = '0';
    std::cout << "=== Задание 3 (замена символа) ===\n";
    std::cout << "Введите старый и новый символы через пробел: ";
    if (!(std::cin >> oldChar >> newChar)) {
        oldChar = 'o';
        newChar = '0';
        std::cout << "(использованы значения по умолчанию: '" << oldChar
                  << "' -> '" << newChar << "')\n";
    } else {
        std::cout << "Замена '" << oldChar << "' -> '" << newChar << "'\n";
    }

    {
        std::ifstream in("text_src.txt");
        std::ofstream out("text_dst.txt");
        char ch = '\0';
        while (in.get(ch)) {
            if (ch == oldChar) {
                ch = newChar;
            }
            out.put(ch);
        }
    }

    std::cout << "Исходный файл text_src.txt:\n";
    printFileLines("text_src.txt");
    std::cout << "Итоговый файл text_dst.txt:\n";
    printFileLines("text_dst.txt");
    std::cout << '\n';
}

// Задание 4 (вар. 3): максимум среди элементов на позициях, кратных 3 (1-based)
static void runTask4() {
    {
        std::ofstream out("ints.txt");
        out << "12 99 17 -5 44 63 8 15 31 100\n";
    }

    std::ifstream in("ints.txt");
    int val = 0;
    int pos = 0;
    bool hasValue = false;
    int best = 0;
    while (in >> val) {
        ++pos;
        if (pos % 3 == 0) {
            if (!hasValue || val > best) {
                best = val;
                hasValue = true;
            }
        }
    }

    std::cout << "=== Задание 4 (позиции, кратные 3 в ints.txt) ===\n";
    std::cout << "Содержимое ints.txt:\n";
    printFileLines("ints.txt");
    if (hasValue) {
        std::cout << "Наибольший элемент на позициях 3, 6, 9, ...: " << best << "\n\n";
    } else {
        std::cout << "В файле меньше 3 элементов.\n\n";
    }
}

// Задание 6 (средний уровень, вар. 3): переписать из f.txt в g.txt точные квадраты
static void runTask6() {
    {
        std::ofstream out("f.txt");
        out << "-4 0 1 3 4 7 9 12 16 25 26 49 64 -9 100\n";
    }

    {
        std::ifstream in("f.txt");
        std::ofstream out("g.txt");
        int x = 0;
        bool first = true;
        while (in >> x) {
            if (x >= 0) {
                int root = static_cast<int>(std::sqrt(static_cast<double>(x)) + 0.5);
                if (root * root == x) {
                    if (!first) {
                        out << ' ';
                    }
                    out << x;
                    first = false;
                }
            }
        }
        out << '\n';
    }

    std::cout << "=== Задание 6 (средний уровень: точные квадраты f.txt -> g.txt) ===\n";
    std::cout << "Исходный f.txt:\n";
    printFileLines("f.txt");
    std::cout << "Точные квадраты в g.txt:\n";
    printFileLines("g.txt");
}

int main() {
    initConsole();
    runTask1();
    runTask2();
    runTask3();
    runTask4();
    runTask6();
    return 0;
}
