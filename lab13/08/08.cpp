#include <iostream>
#include <vector>
#include <typeinfo>
#include "box.hpp"
#include "extbox.hpp"
#include "contents.hpp"
#include "package.hpp"

int main() {
    std::vector<box*> v = {
        new box(10, 6, 5),
        new extbox(10, 8, 5, 1),
        new package(10, 8, 5, 1, 1000, 0.5),
        new box(1, 2, 3),
        new package(20, 10, 10, 2, 500, 0.1),
        new extbox(12, 12, 12, 2),
        new package(8, 8, 8, 1, 100, 0.9),
        new box(4, 4, 4),
        new package(9, 9, 9, 1, 300, 0.2)
    };

    int n_box = 0, n_extbox = 0, n_package = 0;
    for (box *p : v) {
        if (typeid(*p) == typeid(box))
            n_box++;
        else if (typeid(*p) == typeid(extbox))
            n_extbox++;
        else if (typeid(*p) == typeid(package))
            n_package++;
    }
    std::cout << "box     = " << n_box << std::endl;
    std::cout << "extbox  = " << n_extbox << std::endl;
    std::cout << "package = " << n_package << std::endl;

    int d_extbox = 0, d_package = 0;
    for (box *p : v) {
        if (dynamic_cast<extbox*>(p)) d_extbox++;
        if (dynamic_cast<package*>(p)) d_package++;
    }
    std::cout << "dynamic_cast<extbox*>  = " << d_extbox << " (extbox + package)" << std::endl;
    std::cout << "dynamic_cast<package*> = " << d_package << std::endl;

    for (box *p : v)
        delete p;
    return 0;
}
