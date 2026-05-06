#ifndef ASD_SEM2_LAB05_FRACTION_H
#define ASD_SEM2_LAB05_FRACTION_H

#include <iostream>

class Fraction {
public:
    Fraction();
    Fraction(int whole, int numerator, int denominator);
    Fraction(int numerator, int denominator);
    Fraction(const Fraction& other);
    ~Fraction();

    int getWhole() const;
    int getNumerator() const;
    int getDenominator() const;

    void setFraction(int whole, int numerator, int denominator);
    double toDouble() const;

    Fraction operator+(const Fraction& other) const;
    Fraction operator-(const Fraction& other) const;
    Fraction operator*(const Fraction& other) const;
    Fraction operator/(const Fraction& other) const;

    bool operator==(const Fraction& other) const;
    bool operator!=(const Fraction& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Fraction& frac);
    friend std::istream& operator>>(std::istream& is, Fraction& frac);

private:
    int whole_;
    int numerator_;
    int denominator_;

    long long toImproperNumerator() const;
    void normalizeFromImproper(long long num, long long den);
};

#endif
