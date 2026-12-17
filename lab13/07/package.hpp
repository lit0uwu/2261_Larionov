#pragma once
#include "box.hpp"
#include "extbox.hpp"
#include "contents.hpp"

class package: public extbox, public contents {
public:
    package(double _length, double _width, double _height, double _thickness,
            double _price, double _fragility):
        extbox(_length, _width, _height, _thickness),
        contents(_price, _fragility) {}

    double delivery_price() override;
    void addr() override;
};

double package::delivery_price() {
    return contents::delivery_price() + 0.01 * box::volume();
}

void package::addr() {
    extbox::addr();
    contents::addr();
}
