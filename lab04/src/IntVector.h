#ifndef ASD_SEM2_LAB04_INTVECTOR_H
#define ASD_SEM2_LAB04_INTVECTOR_H

class IntVector {
public:
    IntVector();
    explicit IntVector(int count, int value = 0);
    IntVector(const IntVector& other);
    ~IntVector();

    IntVector& operator=(const IntVector& other);

    int getSize() const;
    int getCapacity() const;
    bool isEmpty() const;

    int& operator[](int index);
    const int& operator[](int index) const;

    void reserve(int newCapacity);
    void resize(int newSize, int fillValue = 0);
    void pushBack(int value);
    void popBack();
    void insert(int index, int value);
    void remove(int index);
    void clear();

    int find(int value) const;
    long long sum() const;
    double average() const;
    void print() const;

private:
    int* data_;
    int size_;
    int capacity_;

    void ensureGrowth();
};

#endif
