# Лабораторная работа №1. Файловые потоки ввода-вывода. Работа с текстовыми и бинарными файлами

| Параметр | Значение |
| :--- | :--- |
| Дисциплина | Алгоритмы и структуры данных (семестр 2) |
| Студент | Арчаков Магомед Адамович |
| Группа | ПИЖ-б-о-25-2(1) |
| Вариант | 3 (Базовый и средний уровни) |
| Компилятор | MinGW `g++` (C++17) |
| Репозиторий | Локальный Git-репозиторий (ветка `main`) |

## 1. Цель работы

Освоить работу с файловыми потоками `std::ifstream` и `std::ofstream` в C++, научиться обрабатывать текстовые и бинарные файлы, сериализовать и изменять структуры с помощью методов `read` и `write`, а также отбирать записи по заданным условиям.

## 2. Теоретические сведения

В стандартной библиотеке C++ за работу с файлами отвечает заголовочный файл `<fstream>`:

| Класс | Назначение | Режим по умолчанию |
| :--- | :--- | :--- |
| `std::ifstream` | Чтение из файла | `std::ios::in` |
| `std::ofstream` | Запись в файл | `std::ios::out` |
| `std::fstream` | Чтение и запись | `std::ios::in \| std::ios::out` |

В текстовом режиме данные форматируются как последовательности символов через операторы `<<`, `>>` и функцию `std::getline`. В бинарном режиме (`std::ios::binary`) байты из памяти переносятся в файл и обратно без преобразований с помощью `write(const char*, streamsize)` и `read(char*, streamsize)`. Такой способ удобен для массивов и POD-структур фиксированного размера.

## 3. Постановка задачи (вариант 3)

Выполнить задания варианта 3:

1. `src/text_files_tasks.cpp`:
   - Задание 1: для файла вещественных чисел `a.txt` найти количество нулевых элементов и сумму отрицательных.
   - Задание 2: для двух файлов `a1.txt` и `a2.txt` найти суммарное количество нулевых элементов.
   - Задание 3: в текстовом файле заменить введённый с клавиатуры старый символ на новый, записав результат в новый файл.
   - Задание 4: в файле целых чисел определить наибольший элемент среди позиций, кратных 3.
   - Задание 6 (средний уровень): переписать из файла `f.txt` в `g.txt` все целые числа, являющиеся точными квадратами.
2. `src/text_students_filter.cpp` (Задание 5):
   - Создать текстовый файл с записями о студентах (полный набор анкетных и учебных полей), вывести его содержимое и сохранить в отдельный файл студентов со средним баллом ниже 70.
3. `src/binary_files_tasks.cpp`:
   - Задание 8 (базовый бинарный): создать бинарный файл со сведениями о товарах на складе и определить самый дорогой товар.
   - Задание 9 (средний бинарный): записать латинские символы в бинарный файл и переписать его так, чтобы все буквы стали заглавными.
   - Задание 10 (средний бинарный): создать бинарный файл со сведениями о студентах и увеличить на 30% стипендию тем, у кого нет троек.

## 4. Файлы и сборка

```text
lab01/
├── src/
│   ├── text_files_tasks.cpp      # Задания 1, 2, 3, 4, 6
│   ├── text_students_filter.cpp  # Задание 5 (студенты со ср. баллом < 70)
│   └── binary_files_tasks.cpp    # Задания 8, 9, 10 (бинарные файлы)
└── README.md                     # Отчет по работе
```

Команды компиляции и запуска (PowerShell):

```powershell
g++ -Wall -Wextra -Werror -std=c++17 src/text_files_tasks.cpp -o text_files_tasks.exe
.\text_files_tasks.exe

g++ -Wall -Wextra -Werror -std=c++17 src/text_students_filter.cpp -o text_students_filter.exe
.\text_students_filter.exe

g++ -Wall -Wextra -Werror -std=c++17 src/binary_files_tasks.cpp -o binary_files_tasks.exe
.\binary_files_tasks.exe
```

## 5. Исходный код

### `src/text_files_tasks.cpp`

```cpp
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
```

### `src/text_students_filter.cpp`

```cpp
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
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

struct StudentRecord {
    std::string lastName;
    std::string firstName;
    std::string patronymic;
    std::string gender;
    std::string nationality;
    int heightCm;
    double weightKg;
    int birthYear;
    int birthMonth;
    int birthDay;
    std::string phone;
    std::string postalCode;
    std::string country;
    std::string region;
    std::string district;
    std::string city;
    std::string street;
    std::string house;
    std::string apartment;
    std::string university;
    int course;
    std::string group;
    double averageScore;
    std::string specialty;
};

static std::string serializeRecord(const StudentRecord& s) {
    std::ostringstream oss;
    oss << s.lastName << ';' << s.firstName << ';' << s.patronymic << ';'
        << s.gender << ';' << s.nationality << ';' << s.heightCm << ';'
        << s.weightKg << ';' << s.birthYear << ';' << s.birthMonth << ';'
        << s.birthDay << ';' << s.phone << ';' << s.postalCode << ';'
        << s.country << ';' << s.region << ';' << s.district << ';'
        << s.city << ';' << s.street << ';' << s.house << ';'
        << s.apartment << ';' << s.university << ';' << s.course << ';'
        << s.group << ';' << s.averageScore << ';' << s.specialty;
    return oss.str();
}

static bool parseRecord(const std::string& line, StudentRecord& out) {
    if (line.empty()) {
        return false;
    }
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string token;
    while (std::getline(ss, token, ';')) {
        fields.push_back(token);
    }
    if (fields.size() != 24) {
        return false;
    }
    out.lastName = fields[0];
    out.firstName = fields[1];
    out.patronymic = fields[2];
    out.gender = fields[3];
    out.nationality = fields[4];
    out.heightCm = std::stoi(fields[5]);
    out.weightKg = std::stod(fields[6]);
    out.birthYear = std::stoi(fields[7]);
    out.birthMonth = std::stoi(fields[8]);
    out.birthDay = std::stoi(fields[9]);
    out.phone = fields[10];
    out.postalCode = fields[11];
    out.country = fields[12];
    out.region = fields[13];
    out.district = fields[14];
    out.city = fields[15];
    out.street = fields[16];
    out.house = fields[17];
    out.apartment = fields[18];
    out.university = fields[19];
    out.course = std::stoi(fields[20]);
    out.group = fields[21];
    out.averageScore = std::stod(fields[22]);
    out.specialty = fields[23];
    return true;
}

static void printStudent(const StudentRecord& s) {
    std::cout << s.lastName << ' ' << s.firstName << ' ' << s.patronymic
              << " | " << s.university << ", курс " << s.course
              << ", гр. " << s.group
              << ", спец.: " << s.specialty
              << " | ср. балл: " << s.averageScore
              << " | г. " << s.city << ", ул. " << s.street
              << ", д. " << s.house << ", кв. " << s.apartment
              << " | тел.: " << s.phone << '\n';
}

int main() {
    initConsole();

    const std::string inputPath = "students_in.txt";
    const std::string outputPath = "students_low_gpa.txt";

    // Формируем исходный текстовый файл со сведениями о студентах
    const std::vector<StudentRecord> sample = {
        {"Арчаков", "Магомед", "Адамович", "М", "ингуш", 178, 72.5, 2007, 4, 12,
         "+79280001122", "386102", "Россия", "Ингушетия", "Назрановский", "Магас",
         "Зязикова", "14", "28", "СКФУ", 1, "ПИЖ-б-о-25-2(1)", 84.5, "Программная инженерия"},
        {"Беков", "Адам", "Исаевич", "М", "ингуш", 175, 69.0, 2007, 8, 19,
         "+79280003344", "355000", "Россия", "Ставропольский край", "Промышленный", "Ставрополь",
         "Кулакова", "22", "11", "СКФУ", 1, "ПИЖ-б-о-25-2(1)", 64.2, "Программная инженерия"},
        {"Костоева", "Амина", "Руслановна", "Ж", "ингушка", 165, 54.0, 2007, 1, 25,
         "+79280005566", "355017", "Россия", "Ставропольский край", "Ленинский", "Ставрополь",
         "Ленина", "301", "7", "СКФУ", 1, "ПИЖ-б-о-25-2(2)", 91.0, "Программная инженерия"},
        {"Муталиев", "Тимур", "Алиханович", "М", "ингуш", 181, 76.3, 2006, 11, 3,
         "+79280007788", "355029", "Россия", "Ставропольский край", "Октябрьский", "Ставрополь",
         "Мира", "118", "45", "СКФУ", 1, "ПИЖ-б-о-25-2(1)", 68.5, "Программная инженерия"},
        {"Дзаурова", "Мадина", "Магомедовна", "Ж", "ингушка", 168, 57.2, 2007, 6, 14,
         "+79280009900", "386001", "Россия", "Ингушетия", "Сунженский", "Назрань",
         "Муталиева", "9", "3", "СКФУ", 1, "ПИЖ-б-о-25-2(2)", 59.8, "Программная инженерия"}
    };

    {
        std::ofstream out(inputPath);
        for (const StudentRecord& s : sample) {
            out << serializeRecord(s) << '\n';
        }
    }

    // Читаем и просматриваем весь файл
    std::vector<StudentRecord> allStudents;
    {
        std::ifstream in(inputPath);
        std::string line;
        while (std::getline(in, line)) {
            StudentRecord rec{};
            if (parseRecord(line, rec)) {
                allStudents.push_back(rec);
            }
        }
    }

    std::cout << "=== Содержимое файла " << inputPath << " ===\n";
    for (const StudentRecord& s : allStudents) {
        printStudent(s);
    }

    // Фильтруем студентов со средним баллом ниже 70 и сохраняем в новый файл
    std::vector<StudentRecord> lowGpa;
    {
        std::ofstream out(outputPath);
        for (const StudentRecord& s : allStudents) {
            if (s.averageScore < 70.0) {
                lowGpa.push_back(s);
                out << serializeRecord(s) << '\n';
            }
        }
    }

    std::cout << "\n=== Студенты со средним баллом ниже 70 (сохранено в "
              << outputPath << ") ===\n";
    for (const StudentRecord& s : lowGpa) {
        printStudent(s);
    }

    return 0;
}
```

### `src/binary_files_tasks.cpp`

```cpp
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
```

## 6. Результаты запуска

### Вывод `text_files_tasks.exe` (ввод: `o 0`)

```text
=== Задание 1 (a.txt) ===
Содержимое a.txt:
  3.5 -2.4 0.0 7.1 -1.6 0 -4.0 2.2
Нулевых элементов: 2
Сумма отрицательных: -8

=== Задание 2 (a1.txt и a2.txt) ===
Содержимое a1.txt:
  1.2 0.0 -3.4 0 5.5
Содержимое a2.txt:
  0 -7.0 2.1 0.0 0
Нулей в a1.txt: 2, в a2.txt: 3, всего: 5

=== Задание 3 (замена символа) ===
Введите старый и новый символы через пробел: Замена 'o' -> '0'
Исходный файл text_src.txt:
  Hello world!
  C++ file streams work nicely.
Итоговый файл text_dst.txt:
  Hell0 w0rld!
  C++ file streams w0rk nicely.

=== Задание 4 (позиции, кратные 3 в ints.txt) ===
Содержимое ints.txt:
  12 99 17 -5 44 63 8 15 31 100
Наибольший элемент на позициях 3, 6, 9, ...: 63

=== Задание 6 (средний уровень: точные квадраты f.txt -> g.txt) ===
Исходный f.txt:
  -4 0 1 3 4 7 9 12 16 25 26 49 64 -9 100
Точные квадраты в g.txt:
  0 1 4 9 16 25 49 64 100
```

### Вывод `text_students_filter.exe`

```text
=== Содержимое файла students_in.txt ===
Арчаков Магомед Адамович | СКФУ, курс 1, гр. ПИЖ-б-о-25-2(1), спец.: Программная инженерия | ср. балл: 84.5 | г. Магас, ул. Зязикова, д. 14, кв. 28 | тел.: +79280001122
Беков Адам Исаевич | СКФУ, курс 1, гр. ПИЖ-б-о-25-2(1), спец.: Программная инженерия | ср. балл: 64.2 | г. Ставрополь, ул. Кулакова, д. 22, кв. 11 | тел.: +79280003344
Костоева Амина Руслановна | СКФУ, курс 1, гр. ПИЖ-б-о-25-2(2), спец.: Программная инженерия | ср. балл: 91 | г. Ставрополь, ул. Ленина, д. 301, кв. 7 | тел.: +79280005566
Муталиев Тимур Алиханович | СКФУ, курс 1, гр. ПИЖ-б-о-25-2(1), спец.: Программная инженерия | ср. балл: 68.5 | г. Ставрополь, ул. Мира, д. 118, кв. 45 | тел.: +79280007788
Дзаурова Мадина Магомедовна | СКФУ, курс 1, гр. ПИЖ-б-о-25-2(2), спец.: Программная инженерия | ср. балл: 59.8 | г. Назрань, ул. Муталиева, д. 9, кв. 3 | тел.: +79280009900

=== Студенты со средним баллом ниже 70 (сохранено в students_low_gpa.txt) ===
Беков Адам Исаевич | СКФУ, курс 1, гр. ПИЖ-б-о-25-2(1), спец.: Программная инженерия | ср. балл: 64.2 | г. Ставрополь, ул. Кулакова, д. 22, кв. 11 | тел.: +79280003344
Муталиев Тимур Алиханович | СКФУ, курс 1, гр. ПИЖ-б-о-25-2(1), спец.: Программная инженерия | ср. балл: 68.5 | г. Ставрополь, ул. Мира, д. 118, кв. 45 | тел.: +79280007788
Дзаурова Мадина Магомедовна | СКФУ, курс 1, гр. ПИЖ-б-о-25-2(2), спец.: Программная инженерия | ср. балл: 59.8 | г. Назрань, ул. Муталиева, д. 9, кв. 3 | тел.: +79280009900
```

### Вывод `binary_files_tasks.exe`

```text
=== Задание 8 (бинарный файл warehouse.bin) ===
  Монитор 27" | 24500 руб. / шт.
  Клавиатура механическая | 5900 руб. / шт.
  Кабель HDMI 2м | 750 руб. / шт.
  Ноутбук рабочий | 78900 руб. / шт.
  Бумага А4 | 490 руб. / пачка
Самый дорогой товар: Ноутбук рабочий (78900 руб., ед. изм.: шт.)

=== Задание 9 (бинарный файл символов latin_chars.bin) ===
До изменения:    a B c d Z m x Q r 
После изменения: A B C D Z M X Q R 

=== Задание 10 (бинарный файл students.bin) ===
До перерасчета:
  Арчаков М. А. (ПИЖ-б-о-25-2(1)) | оценки: 5, 5, 4 | стипендия: 3000.00 руб.
  Беков А. И. (ПИЖ-б-о-25-2(1)) | оценки: 4, 3, 5 | стипендия: 3000.00 руб.
  Костоева А. Р. (ПИЖ-б-о-25-2(2)) | оценки: 5, 5, 5 | стипендия: 4200.00 руб.
  Муталиев Т. А. (ПИЖ-б-о-25-2(1)) | оценки: 3, 4, 4 | стипендия: 2500.00 руб.
После перерасчета (+30% студентам без троек):
  Арчаков М. А. (ПИЖ-б-о-25-2(1)) | оценки: 5, 5, 4 | стипендия: 3900.00 руб.
  Беков А. И. (ПИЖ-б-о-25-2(1)) | оценки: 4, 3, 5 | стипендия: 3000.00 руб.
  Костоева А. Р. (ПИЖ-б-о-25-2(2)) | оценки: 5, 5, 5 | стипендия: 5460.00 руб.
  Муталиев Т. А. (ПИЖ-б-о-25-2(1)) | оценки: 3, 4, 4 | стипендия: 2500.00 руб.
```

## 7. Анализ результатов

При работе с текстовыми записями, содержащими пробелы в полях вроде названия университета или специальности, разделитель `;` и чтение через `std::getline(..., ';')` оказались надежнее оператора `>>`, так как последний разбивает строку по любому пробельному символу. В бинарном режиме важно использовать фиксированные `char[]` массивы вместо `std::string`, поскольку запись сырой памяти `std::string` сохраняет внутренние указатели, а не сами символы.

## 8. Выводы

В работе выполнены все текстовые и бинарные задания варианта 3: подсчет нулей и суммирование в числовых файлах, посимвольная замена, отбор по кратным позициям и точным квадратам, фильтрация студентов по среднему баллу, поиск самого дорогого товара на складе, преобразование символов и пересчет стипендий в бинарных файлах. Все три программы компилируются без предупреждений и корректно обрабатывают данные.
