#include <iostream>
#include "box.hpp"
#include "extbox.hpp"

int main() {
    extbox b(10, 8, 5, 1);
    b.addr();
    b.print();
    std::cout << "volume = " << b.volume() << std::endl;
    return 0;
}
