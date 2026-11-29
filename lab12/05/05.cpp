#include <iostream>

int main() {
    int a = 10;
    int b = 20;

    int* x = &a;
    int* y = &b;

    std::cout << "До:\n";
    std::cout << "a = " << a << ", b = " << b << "\n";
    std::cout << "x -> " << x << " (a), y -> " << y << " (b)\n\n";

    x = y;

    std::cout << "После x = y:\n";
    std::cout << "a = " << a << ", b = " << b << "\n";
    std::cout << "*x = " << *x << ", x == y: " << (x == y) << "\n\n";

    x = &a;
    a = 10;
    b = 20;

    *x = *y;

    std::cout << "После *x = *y:\n";
    std::cout << "a = " << a << ", b = " << b << "\n";
    std::cout << "x == &a: " << (x == &a) << ", x == y: " << (x == y) << "\n";

    return 0;
}
