#ifndef ASD_SEM2_LAB03_DATE3_H
#define ASD_SEM2_LAB03_DATE3_H

#include <string>

class Date3 {
public:
    Date3();
    Date3(int day, int month, int year);
    Date3(const Date3& other);
    ~Date3();

    int getDay() const;
    int getMonth() const;
    int getYear() const;

    void setDate(int day, int month, int year);
    void setDay(int day);
    void setMonth(int month);
    void setYear(int year);

    bool isDayEqualMonth() const;
    void addOneMonth();
    std::string toString() const;

    static bool isLeapYear(int year);
    static int daysInMonth(int month, int year);

private:
    int day_;
    int month_;
    int year_;

    static void validateDate(int day, int month, int year);
};

#endif
