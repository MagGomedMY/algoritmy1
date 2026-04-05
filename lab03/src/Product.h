#ifndef ASD_SEM2_LAB03_PRODUCT_H
#define ASD_SEM2_LAB03_PRODUCT_H

#include <string>

class Product {
public:
    Product();
    Product(double price, int quantity);
    Product(const Product& other);
    ~Product();

    double getPrice() const;
    int getQuantity() const;

    void setPrice(double price);
    void setQuantity(int quantity);

    double getTotalCost() const;
    std::string toString() const;

private:
    double price_;
    int quantity_;
};

#endif
