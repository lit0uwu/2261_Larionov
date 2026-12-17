#include <iostream>
#include "box.hpp"
#include "extbox.hpp"

int main() {
    box a(10, 6, 5);
    extbox b(10, 8, 5, 1);
    box *x = new box(10, 6, 1);
    box *y = new extbox(10, 6, 5, 1);
    std::cout << "volume = " << a.volume() << std::endl;
    std::cout << "volume = " << b.volume() << std::endl;
    std::cout << "volume = " << x->volume() << std::endl;
    std::cout << "volume = " << y->volume() << std::endl;
    delete x;
    delete y;
    return 0;
}
