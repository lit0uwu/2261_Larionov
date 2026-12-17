#include <iostream>
#include "box.hpp"
#include "extbox.hpp"
#include "contents.hpp"
#include "package.hpp"

int main() {
    package a(10, 8, 5, 1, 1000, 0.5);
    package *p = new package(10, 8, 5, 1, 1000, 0.5);

    std::cout << "stack: &a = " << &a << ", size = " << sizeof(package) << std::endl;
    a.addr();
    std::cout << "heap:  p  = " << p << std::endl;
    p->addr();

    std::cout << "delivery_price = " << a.delivery_price() << std::endl;

    box *b = p;
    extbox *e = p;
    contents *c = p;
    std::cout << "package*:  " << p << std::endl;
    std::cout << "box*:      " << b << std::endl;
    std::cout << "extbox*:   " << e << std::endl;
    std::cout << "contents*: " << c << std::endl;
    std::cout << "delivery_price via contents* = " << c->delivery_price() << std::endl;

    delete p;
    return 0;
}
