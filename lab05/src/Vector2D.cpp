#include "Vector2D.h"

#include <cmath>
#include <iomanip>
#include <stdexcept>

namespace {
constexpr double kEps = 1e-9;
}

Vector2D::Vector2D() : x_(0.0), y_(0.0) {}

Vector2D::Vector2D(double x, double y) : x_(x), y_(y) {}

Vector2D::Vector2D(const Vector2D& other) : x_(other.x_), y_(other.y_) {}

Vector2D::~Vector2D() {}

double Vector2D::getX() const {
    return x_;
}

double Vector2D::getY() const {
    return y_;
}

void Vector2D::setX(double x) {
    x_ = x;
}

void Vector2D::setY(double y) {
    y_ = y;
}

double Vector2D::length() const {
    return std::hypot(x_, y_);
}

double Vector2D::dot(const Vector2D& other) const {
    return x_ * other.x_ + y_ * other.y_;
}

double Vector2D::cross(const Vector2D& other) const {
    return x_ * other.y_ - y_ * other.x_;
}

Vector2D Vector2D::operator+(const Vector2D& other) const {
    return Vector2D(x_ + other.x_, y_ + other.y_);
}

Vector2D Vector2D::operator-(const Vector2D& other) const {
    return Vector2D(x_ - other.x_, y_ - other.y_);
}

Vector2D Vector2D::operator*(double scalar) const {
    return Vector2D(x_ * scalar, y_ * scalar);
}

Vector2D Vector2D::operator/(double scalar) const {
    if (std::fabs(scalar) < kEps) {
        throw std::invalid_argument("Деление вектора на ноль невозможно.");
    }
    return Vector2D(x_ / scalar, y_ / scalar);
}

Vector2D& Vector2D::operator+=(const Vector2D& other) {
    x_ += other.x_;
    y_ += other.y_;
    return *this;
}

Vector2D& Vector2D::operator-=(const Vector2D& other) {
    x_ -= other.x_;
    y_ -= other.y_;
    return *this;
}

Vector2D& Vector2D::operator*=(double scalar) {
    x_ *= scalar;
    y_ *= scalar;
    return *this;
}

Vector2D& Vector2D::operator/=(double scalar) {
    if (std::fabs(scalar) < kEps) {
        throw std::invalid_argument("Деление вектора на ноль невозможно.");
    }
    x_ /= scalar;
    y_ /= scalar;
    return *this;
}

Vector2D& Vector2D::operator++() {
    ++x_;
    ++y_;
    return *this;
}

Vector2D Vector2D::operator++(int) {
    Vector2D previous(*this);
    ++(*this);
    return previous;
}

Vector2D& Vector2D::operator--() {
    --x_;
    --y_;
    return *this;
}

Vector2D Vector2D::operator--(int) {
    Vector2D previous(*this);
    --(*this);
    return previous;
}

bool Vector2D::operator==(const Vector2D& other) const {
    return std::fabs(x_ - other.x_) < kEps && std::fabs(y_ - other.y_) < kEps;
}

bool Vector2D::operator!=(const Vector2D& other) const {
    return !(*this == other);
}

bool Vector2D::operator<(const Vector2D& other) const {
    return length() + kEps < other.length();
}

bool Vector2D::operator>(const Vector2D& other) const {
    return other < *this;
}

bool Vector2D::operator<=(const Vector2D& other) const {
    return !(other < *this);
}

bool Vector2D::operator>=(const Vector2D& other) const {
    return !(*this < other);
}

double Vector2D::operator()() const {
    return length();
}

Vector2D Vector2D::operator()(double factor) const {
    return Vector2D(x_ * factor, y_ * factor);
}

Vector2D operator*(double scalar, const Vector2D& vec) {
    return Vector2D(scalar * vec.x_, scalar * vec.y_);
}

std::ostream& operator<<(std::ostream& os, const Vector2D& vec) {
    os << "(" << vec.x_ << ", " << vec.y_ << ")";
    return os;
}

std::istream& operator>>(std::istream& is, Vector2D& vec) {
    double x = 0.0;
    double y = 0.0;
    if (is >> x >> y) {
        vec.x_ = x;
        vec.y_ = y;
    }
    return is;
}
