#ifndef ASD_SEM2_LAB05_VECTOR2D_H
#define ASD_SEM2_LAB05_VECTOR2D_H

#include <iostream>

class Vector2D {
public:
    Vector2D();
    Vector2D(double x, double y);
    Vector2D(const Vector2D& other);
    ~Vector2D();

    double getX() const;
    double getY() const;
    void setX(double x);
    void setY(double y);

    double length() const;
    double dot(const Vector2D& other) const;
    double cross(const Vector2D& other) const;

    Vector2D operator+(const Vector2D& other) const;
    Vector2D operator-(const Vector2D& other) const;
    Vector2D operator*(double scalar) const;
    Vector2D operator/(double scalar) const;

    Vector2D& operator+=(const Vector2D& other);
    Vector2D& operator-=(const Vector2D& other);
    Vector2D& operator*=(double scalar);
    Vector2D& operator/=(double scalar);

    Vector2D& operator++();
    Vector2D operator++(int);
    Vector2D& operator--();
    Vector2D operator--(int);

    bool operator==(const Vector2D& other) const;
    bool operator!=(const Vector2D& other) const;
    bool operator<(const Vector2D& other) const;
    bool operator>(const Vector2D& other) const;
    bool operator<=(const Vector2D& other) const;
    bool operator>=(const Vector2D& other) const;

    double operator()() const;
    Vector2D operator()(double factor) const;

    friend Vector2D operator*(double scalar, const Vector2D& vec);
    friend std::ostream& operator<<(std::ostream& os, const Vector2D& vec);
    friend std::istream& operator>>(std::istream& is, Vector2D& vec);

private:
    double x_;
    double y_;
};

#endif
