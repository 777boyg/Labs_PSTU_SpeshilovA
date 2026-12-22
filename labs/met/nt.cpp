#include <iostream>
#include <cmath>
using namespace std;

double f(double x)  { return x*x*x - 2*x - 5; }
double pr(double x) { return 3*x*x - 2; }

double nt(double x, double eps) {
    while (fabs(f(x)) > eps)
        x = x - f(x) / pr(x);
    return x;
}

int main() {
    cout << "Корень (Ньютон): " << nt(2.5, 1e-6) << endl;
}
