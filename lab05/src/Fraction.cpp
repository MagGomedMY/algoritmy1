#include "Fraction.h"

#include <cstdlib>
#include <numeric>
#include <stdexcept>

namespace {

long long gcdLong(long long a, long long b) {
    a = std::llabs(a);
    b = std::llabs(b);
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a == 0 ? 1 : a;
}

}  // namespace

Fraction::Fraction() : whole_(0), numerator_(0), denominator_(1) {}

Fraction::Fraction(int whole, int numerator, int denominator)
    : whole_(0), numerator_(0), denominator_(1) {
    setFraction(whole, numerator, denominator);
}

Fraction::Fraction(int numerator, int denominator)
    : whole_(0), numerator_(0), denominator_(1) {
    setFraction(0, numerator, denominator);
}

Fraction::Fraction(const Fraction& other)
    : whole_(other.whole_),
      numerator_(other.numerator_),
      denominator_(other.denominator_) {}

Fraction::~Fraction() {}

int Fraction::getWhole() const {
    return whole_;
}

int Fraction::getNumerator() const {
    return numerator_;
}

int Fraction::getDenominator() const {
    return denominator_;
}

long long Fraction::toImproperNumerator() const {
    if (whole_ < 0) {
        return static_cast<long long>(whole_) * denominator_ - numerator_;
    }
    return static_cast<long long>(whole_) * denominator_ + numerator_;
}

void Fraction::normalizeFromImproper(long long num, long long den) {
    if (den == 0) {
        throw std::invalid_argument("Знаменатель дроби не может быть равен нулю.");
    }
    if (den < 0) {
        num = -num;
        den = -den;
    }
    if (num == 0) {
        whole_ = 0;
        numerator_ = 0;
        denominator_ = 1;
        return;
    }

    const long long divisor = gcdLong(num, den);
    num /= divisor;
    den /= divisor;

    whole_ = static_cast<int>(num / den);
    const long long rem = num % den;
    if (whole_ == 0) {
        numerator_ = static_cast<int>(rem);
    } else {
        numerator_ = static_cast<int>(std::llabs(rem));
    }
    denominator_ = static_cast<int>(den);
}

void Fraction::setFraction(int whole, int numerator, int denominator) {
    if (denominator == 0) {
        throw std::invalid_argument("Знаменатель дроби не может быть равен нулю.");
    }
    long long num = numerator;
    long long den = denominator;
    if (den < 0) {
        num = -num;
        den = -den;
    }
    long long improper = 0;
    if (whole < 0 && num > 0) {
        improper = static_cast<long long>(whole) * den - num;
    } else {
        improper = static_cast<long long>(whole) * den + num;
    }
    normalizeFromImproper(improper, den);
}

double Fraction::toDouble() const {
    return static_cast<double>(toImproperNumerator()) / static_cast<double>(denominator_);
}

Fraction Fraction::operator+(const Fraction& other) const {
    const long long num = toImproperNumerator() * other.denominator_ +
                          other.toImproperNumerator() * denominator_;
    const long long den = static_cast<long long>(denominator_) * other.denominator_;
    Fraction result;
    result.normalizeFromImproper(num, den);
    return result;
}

Fraction Fraction::operator-(const Fraction& other) const {
    const long long num = toImproperNumerator() * other.denominator_ -
                          other.toImproperNumerator() * denominator_;
    const long long den = static_cast<long long>(denominator_) * other.denominator_;
    Fraction result;
    result.normalizeFromImproper(num, den);
    return result;
}

Fraction Fraction::operator*(const Fraction& other) const {
    const long long num = toImproperNumerator() * other.toImproperNumerator();
    const long long den = static_cast<long long>(denominator_) * other.denominator_;
    Fraction result;
    result.normalizeFromImproper(num, den);
    return result;
}

Fraction Fraction::operator/(const Fraction& other) const {
    const long long rightNum = other.toImproperNumerator();
    if (rightNum == 0) {
        throw std::invalid_argument("Деление на нулевую дробь невозможно.");
    }
    const long long num = toImproperNumerator() * other.denominator_;
    const long long den = static_cast<long long>(denominator_) * rightNum;
    Fraction result;
    result.normalizeFromImproper(num, den);
    return result;
}

bool Fraction::operator==(const Fraction& other) const {
    return whole_ == other.whole_ &&
           numerator_ == other.numerator_ &&
           denominator_ == other.denominator_;
}

bool Fraction::operator!=(const Fraction& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Fraction& frac) {
    if (frac.numerator_ == 0) {
        os << frac.whole_;
    } else if (frac.whole_ == 0) {
        os << frac.numerator_ << "/" << frac.denominator_;
    } else {
        os << frac.whole_ << " " << frac.numerator_ << "/" << frac.denominator_;
    }
    return os;
}

std::istream& operator>>(std::istream& is, Fraction& frac) {
    int whole = 0;
    int numerator = 0;
    int denominator = 1;
    if (is >> whole >> numerator >> denominator) {
        frac.setFraction(whole, numerator, denominator);
    }
    return is;
}
