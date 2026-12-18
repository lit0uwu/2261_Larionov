#include <string>
#include <complex>
#include <iostream>

template <typename T>
T _abs(T x) {
    if (x < T()) {
        return -x;
    } else {
        return x;
    }
}

int main() {
    int a = -5, b = 8;
    double f = -2.8, q = -4.3;
    std::string s = "hello", t = "goodbye";
    std::complex<double> c = {3.0, -2.0}, d = {-2.0, 3.0};

    std::cout << _abs(a) << std::endl;
    std::cout << _abs(f) << std::endl;
    // std::cout << _abs(s) << std::endl;
    // Для std::string не определен оператор унарный -
    // std::cout << _abs(c) << std::endl;
    // Для std::complex не определен оператор <
    return 0;
}
