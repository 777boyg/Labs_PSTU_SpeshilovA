#include <iostream>
#include <cmath>
using namespace std;

double phi(double x) { return cbrt(2*x + 5); }

double it(double x, double eps) {
    double xNew;
    while (fabs((xNew = phi(x)) - x) > eps)
        x = xNew;
    return x;
}

int main() {
    cout << "Корень: " << it(2.0, 1e-6) << endl;
}
