#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;

public:
    box(double _length, double _width, double _height)
        : length(_length), width(_width), height(_height) {}
    virtual ~box() {}

    virtual double volume();
    void addr();
    void print();
};

double box::volume() {
    std::cout << "box::volume" << std::endl;
    return length * width * height;
}

void box::addr() {
    std::cout << "length = " << &length << std::endl;
    std::cout << "width  = " << &width << std::endl;
    std::cout << "height = " << &height << std::endl;
}

void box::print() {
    std::cout << "length = " << length << std::endl;
    std::cout << "width  = " << width << std::endl;
    std::cout << "height = " << height << std::endl;
}
