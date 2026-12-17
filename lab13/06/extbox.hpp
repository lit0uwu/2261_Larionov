#pragma once
#include "box.hpp"

class extbox: public box {
private:
    double thickness;
public:
    extbox(double _length, double _width, double _height, double _thickness):
        box(_length, _width, _height), thickness(_thickness) {
    }
    double volume() override;
    void addr() override;
    void print() override;
};

double extbox::volume() {
    return (length - 2*thickness) * (width - 2*thickness) * (height - 2*thickness);
}

void extbox::addr() {
    box::addr();
    std::cout << "thickn = " << &thickness << std::endl;
}

void extbox::print() {
    box::print();
    std::cout << "thickn = " << thickness << std::endl;
}
