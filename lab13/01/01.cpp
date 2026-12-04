#include <iostream>
#include "box.hpp"

int main() {
    box b(10, 6, 3);
    b.addr();
    b.print();
    std::cout << "volume = " << b.volume() << std::endl;
    return 0;
}
