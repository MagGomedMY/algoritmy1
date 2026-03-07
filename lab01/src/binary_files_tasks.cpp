#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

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

struct WarehouseItem {
    char name[64];
    double price;
    char unit[24];
};

struct BinaryStudent {
    char fio[64];
    char group[32];
    int grades[3];
    double scholarship;
};

// Задание 8 (базовый бинарный, вар. 3): самый дорогой товар на складе
static void runTask8() {
    const char* file = "warehouse.bin";
    const WarehouseItem items[] = {
        {"Монитор 27\"", 24500.0, "шт."},
        {"Клавиатура механическая", 5900.0, "шт."},
        {"Кабель HDMI 2м", 750.0, "шт."},
        {"Ноутбук рабочий", 78900.0, "шт."},
        {"Бумага А4", 490.0, "пачка"}
    };

    {
        std::ofstream out(file, std::ios::binary);
        for (const auto& item : items) {
            out.write(reinterpret_cast<const char*>(&item), sizeof(WarehouseItem));
        }
    }

    std::vector<WarehouseItem> loaded;
    {
        std::ifstream in(file, std::ios::binary);
        WarehouseItem buf{};
        while (in.read(reinterpret_cast<char*>(&buf), sizeof(WarehouseItem))) {
            loaded.push_back(buf);
        }
    }

    std::cout << "=== Задание 8 (бинарный файл warehouse.bin) ===\n";
    if (!loaded.empty()) {
        size_t maxIdx = 0;
        for (size_t i = 0; i < loaded.size(); ++i) {
            std::cout << "  " << loaded[i].name << " | "
                      << loaded[i].price << " руб. / " << loaded[i].unit << '\n';
            if (loaded[i].price > loaded[maxIdx].price) {
                maxIdx = i;
            }
        }
        std::cout << "Самый дорогой товар: " << loaded[maxIdx].name
                  << " (" << loaded[maxIdx].price << " руб., ед. изм.: "
                  << loaded[maxIdx].unit << ")\n\n";
    }
}

// Задание 9 (средний бинарный, вар. 3): перевод латинских символов в заглавные
static void runTask9() {
    const char* file = "latin_chars.bin";
    const char initial[] = {'a', 'B', 'c', 'd', 'Z', 'm', 'x', 'Q', 'r'};

    {
        std::ofstream out(file, std::ios::binary);
        out.write(initial, sizeof(initial));
    }

    auto readAll = [&](std::vector<char>& dst) {
        dst.clear();
        std::ifstream in(file, std::ios::binary);
        char ch = '\0';
        while (in.read(&ch, sizeof(char))) {
            dst.push_back(ch);
        }
    };

    std::vector<char> chars;
    readAll(chars);

    std::cout << "=== Задание 9 (бинарный файл символов latin_chars.bin) ===\n";
    std::cout << "До изменения:    ";
    for (char c : chars) {
        std::cout << c << ' ';
    }
    std::cout << '\n';

    for (char& c : chars) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    {
        std::ofstream out(file, std::ios::binary | std::ios::trunc);
        if (!chars.empty()) {
            out.write(chars.data(), static_cast<std::streamsize>(chars.size()));
        }
    }

    readAll(chars);
    std::cout << "После изменения: ";
    for (char c : chars) {
        std::cout << c << ' ';
    }
    std::cout << "\n\n";
}

// Задание 10 (средний бинарный, вар. 3): +30% к стипендии студентам без троек
static void runTask10() {
    const char* file = "students.bin";
    const BinaryStudent initial[] = {
        {"Арчаков М. А.", "ПИЖ-б-о-25-2(1)", {5, 5, 4}, 3000.0},
        {"Беков А. И.", "ПИЖ-б-о-25-2(1)", {4, 3, 5}, 3000.0},
        {"Костоева А. Р.", "ПИЖ-б-о-25-2(2)", {5, 5, 5}, 4200.0},
        {"Муталиев Т. А.", "ПИЖ-б-о-25-2(1)", {3, 4, 4}, 2500.0}
    };

    {
        std::ofstream out(file, std::ios::binary);
        for (const auto& s : initial) {
            out.write(reinterpret_cast<const char*>(&s), sizeof(BinaryStudent));
        }
    }

    auto loadStudents = [&]() {
        std::vector<BinaryStudent> res;
        std::ifstream in(file, std::ios::binary);
        BinaryStudent s{};
        while (in.read(reinterpret_cast<char*>(&s), sizeof(BinaryStudent))) {
            res.push_back(s);
        }
        return res;
    };

    auto printStudents = [](const std::vector<BinaryStudent>& list) {
        for (const auto& s : list) {
            std::cout << "  " << s.fio << " (" << s.group << ") | оценки: "
                      << s.grades[0] << ", " << s.grades[1] << ", " << s.grades[2]
                      << " | стипендия: " << std::fixed << std::setprecision(2)
                      << s.scholarship << " руб.\n";
        }
    };

    std::vector<BinaryStudent> students = loadStudents();
    std::cout << "=== Задание 10 (бинарный файл students.bin) ===\n";
    std::cout << "До перерасчета:\n";
    printStudents(students);

    for (auto& s : students) {
        bool noThreesOrTwos = true;
        for (int g : s.grades) {
            if (g <= 3) {
                noThreesOrTwos = false;
                break;
            }
        }
        if (noThreesOrTwos) {
            s.scholarship *= 1.30;
        }
    }

    {
        std::ofstream out(file, std::ios::binary | std::ios::trunc);
        for (const auto& s : students) {
            out.write(reinterpret_cast<const char*>(&s), sizeof(BinaryStudent));
        }
    }

    students = loadStudents();
    std::cout << "После перерасчета (+30% студентам без троек):\n";
    printStudents(students);
}

int main() {
    initConsole();
    runTask8();
    runTask9();
    runTask10();
    return 0;
}
