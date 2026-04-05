#include "Product.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

Product::Product() : price_(0.0), quantity_(0) {}

Product::Product(double price, int quantity) : price_(0.0), quantity_(0) {
    setPrice(price);
    setQuantity(quantity);
}

Product::Product(const Product& other)
    : price_(other.price_), quantity_(other.quantity_) {}

Product::~Product() {
    std::cout << "[~Product] Освобождение объекта (цена=" << price_
              << ", количество=" << quantity_ << ")\n";
}

double Product::getPrice() const {
    return price_;
}

int Product::getQuantity() const {
    return quantity_;
}

void Product::setPrice(double price) {
    if (price < 0.0) {
        throw std::invalid_argument("Цена товара не может быть отрицательной.");
    }
    price_ = price;
}

void Product::setQuantity(int quantity) {
    if (quantity < 0) {
        throw std::invalid_argument("Количество товара не может быть отрицательным.");
    }
    quantity_ = quantity;
}

double Product::getTotalCost() const {
    return price_ * static_cast<double>(quantity_);
}

std::string Product::toString() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << "Product{цена=" << price_
        << " руб., количество=" << quantity_
        << " шт., общая стоимость=" << getTotalCost() << " руб.}";
    return oss.str();
}
