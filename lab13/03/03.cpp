#include <iostream>
#include "box.hpp"
#include "extbox.hpp"

int main() {
    box a(10, 6, 5);
    extbox b(10, 8, 5, 1);
    box *x = new box(10, 6, 1);
    extbox *y = new extbox(10, 6, 5, 1);

    std::cout << "stack box:    &a = " << &a << ", size = " << sizeof(a) << std::endl;
    a.addr();
    std::cout << "stack extbox: &b = " << &b << ", size = " << sizeof(b) << std::endl;
    b.addr();
    std::cout << "heap box:     x  = " << x << ", size = " << sizeof(box) << std::endl;
    x->addr();
    std::cout << "heap extbox:  y  = " << y << ", size = " << sizeof(extbox) << std::endl;
    y->addr();

    std::cout << "volume a = " << a.volume() << std::endl;
    std::cout << "volume b = " << b.volume() << std::endl;
    std::cout << "volume x = " << x->volume() << std::endl;
    std::cout << "volume y = " << y->volume() << std::endl;

    delete x;
    delete y;
    return 0;
}
