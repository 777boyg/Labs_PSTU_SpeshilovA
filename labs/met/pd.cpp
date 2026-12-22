#include <iostream>
#include <cmath>
using namespace std;

double f(double x) { return x*x*x - 2*x - 5; }

double pd(double a, double b, double eps) {
    while (b - a > eps) {
        double c = (a + b) / 2;
        if (f(a) * f(c) < 0) b = c;
        else                 a = c;
    }
    return (a + b) / 2;
}

int main() {
    cout << "Корень: " << pd(2, 3, 1e-6) << endl;
}
