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
