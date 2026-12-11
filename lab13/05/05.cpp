#include <iostream>
#include "box.hpp"
#include "extbox.hpp"

int main() {
    box a(10, 6, 5);
    extbox b(10, 8, 5, 1);
    std::cout << "&a = " << &a << " object size " << sizeof(a) << std::endl;
    a.addr();
    std::cout << "&b = " << &b << " object size " << sizeof(b) << std::endl;
    b.addr();
    return 0;
}
