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
