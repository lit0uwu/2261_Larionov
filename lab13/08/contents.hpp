#pragma once
#include <iostream>

class contents {
protected:
    double price;
    double fragility;

public:
    contents(double _price, double _fragility)
        : price(_price), fragility(_fragility) {}
    virtual ~contents() {}

    virtual double delivery_price();
    void addr();
};

double contents::delivery_price() {
    return price * 0.05 + price * fragility * 0.1;
}

void contents::addr() {
    std::cout << "price  = " << &price << std::endl;
    std::cout << "fragil = " << &fragility << std::endl;
}
