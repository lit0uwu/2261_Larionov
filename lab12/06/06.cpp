#include <iostream>

class rational {
private:
    long long nom;
    unsigned long long denom;

public:
    rational() : nom(0), denom(1) {}

    rational(long long n) : nom(n), denom(1) {}

    rational(long long n, unsigned long long d) : nom(n), denom(d) {}

    rational(const rational& other) : nom(other.nom), denom(other.denom) {}

    void print() const {
        std::cout << nom << "/" << denom << "\n";
    }
};

int main() {
    rational a;
    rational b = 3;
    rational c(-2, 3);
    rational d = c;

    a.print();
    b.print();
    c.print();
    d.print();
}
