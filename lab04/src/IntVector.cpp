#include "IntVector.h"

#include <iostream>
#include <stdexcept>

IntVector::IntVector() : data_(nullptr), size_(0), capacity_(0) {}

IntVector::IntVector(int count, int value) : data_(nullptr), size_(0), capacity_(0) {
    if (count < 0) {
        throw std::invalid_argument("Размер вектора не может быть отрицательным.");
    }
    if (count > 0) {
        data_ = new int[count];
        size_ = count;
        capacity_ = count;
        for (int i = 0; i < count; ++i) {
            data_[i] = value;
        }
    }
}

IntVector::IntVector(const IntVector& other)
    : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {
    if (capacity_ > 0) {
        data_ = new int[capacity_];
        for (int i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }
}

IntVector::~IntVector() {
    delete[] data_;
    data_ = nullptr;
}

IntVector& IntVector::operator=(const IntVector& other) {
    if (this != &other) {
        int* newData = nullptr;
        if (other.capacity_ > 0) {
            newData = new int[other.capacity_];
            for (int i = 0; i < other.size_; ++i) {
                newData[i] = other.data_[i];
            }
        }
        delete[] data_;
        data_ = newData;
        size_ = other.size_;
        capacity_ = other.capacity_;
    }
    return *this;
}

int IntVector::getSize() const {
    return size_;
}

int IntVector::getCapacity() const {
    return capacity_;
}

bool IntVector::isEmpty() const {
    return size_ == 0;
}

int& IntVector::operator[](int index) {
    if (index < 0 || index >= size_) {
        throw std::out_of_range("Индекс выходит за пределы вектора.");
    }
    return data_[index];
}

const int& IntVector::operator[](int index) const {
    if (index < 0 || index >= size_) {
        throw std::out_of_range("Индекс выходит за пределы вектора.");
    }
    return data_[index];
}

void IntVector::reserve(int newCapacity) {
    if (newCapacity <= capacity_) {
        return;
    }
    int* newData = new int[newCapacity];
    for (int i = 0; i < size_; ++i) {
        newData[i] = data_[i];
    }
    delete[] data_;
    data_ = newData;
    capacity_ = newCapacity;
}

void IntVector::ensureGrowth() {
    if (size_ == capacity_) {
        reserve(capacity_ == 0 ? 4 : capacity_ * 2);
    }
}

void IntVector::resize(int newSize, int fillValue) {
    if (newSize < 0) {
        throw std::invalid_argument("Новый размер не может быть отрицательным.");
    }
    if (newSize > capacity_) {
        reserve(newSize);
    }
    for (int i = size_; i < newSize; ++i) {
        data_[i] = fillValue;
    }
    size_ = newSize;
}

void IntVector::pushBack(int value) {
    ensureGrowth();
    data_[size_] = value;
    ++size_;
}

void IntVector::popBack() {
    if (isEmpty()) {
        throw std::underflow_error("Нельзя удалить элемент из пустого вектора.");
    }
    --size_;
}

void IntVector::insert(int index, int value) {
    if (index < 0 || index > size_) {
        throw std::out_of_range("Некорректный индекс для вставки.");
    }
    ensureGrowth();
    for (int i = size_; i > index; --i) {
        data_[i] = data_[i - 1];
    }
    data_[index] = value;
    ++size_;
}

void IntVector::remove(int index) {
    if (index < 0 || index >= size_) {
        throw std::out_of_range("Некорректный индекс для удаления.");
    }
    for (int i = index; i + 1 < size_; ++i) {
        data_[i] = data_[i + 1];
    }
    --size_;
}

void IntVector::clear() {
    size_ = 0;
}

int IntVector::find(int value) const {
    for (int i = 0; i < size_; ++i) {
        if (data_[i] == value) {
            return i;
        }
    }
    return -1;
}

long long IntVector::sum() const {
    long long total = 0;
    for (int i = 0; i < size_; ++i) {
        total += static_cast<long long>(data_[i]);
    }
    return total;
}

double IntVector::average() const {
    if (isEmpty()) {
        throw std::underflow_error("Нельзя вычислить среднее арифметическое пустого вектора.");
    }
    return static_cast<double>(sum()) / static_cast<double>(size_);
}

void IntVector::print() const {
    std::cout << "[";
    for (int i = 0; i < size_; ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << data_[i];
    }
    std::cout << "] (size=" << size_ << ", capacity=" << capacity_ << ")\n";
}
