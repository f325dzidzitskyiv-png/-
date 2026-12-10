#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

class ZavdClass {
    double a = 1, b = 1;
public:
    void Fn_b(double x, double y, double z) {
        double b1 = 2 * x + cos(pow(fabs(y - 3 * z), 1.0 / 3.0));
        double b2 = 2.1 + pow(sin(pow(fabs(x * x * x - y), 0.2)), 2);
        double b3 = pow(log(fabs((z - x) / (x + y))), 2);
        b = b1 / b2 + b3;
    }

    void Fn_a(double x, double y, double z) {
        double a1 = pow(fabs(z), 0.43);
        double a2 = exp(y - x) + sqrt(pow(fabs(y * y + b), 0.22));
        double a3 = 1 + x * x * fabs(y - pow(tan(z), 2));
        a = a1 + a2 / a3;
    }

    double geta() const { return a; }
    double getb() const { return b; }
};

int main() {
    ZavdClass zvd;
    double x = 0.96, y = 0.94, z = -2.64; 

    // Завдання 1: обчислення в точці
    zvd.Fn_b(x, y, z);
    zvd.Fn_a(x, y, z);
    cout << fixed << setprecision(5);
    cout << "Zavdannya 1:\na = " << zvd.geta() << "\nb = " << zvd.getb() << "\n\n";

    // Завдання 2: табулювання x від -1 до 1 з кроком 0.2
    cout << "Zavdannya 2:\n" << setw(8) << "x" << setw(15) << "a" << setw(15) << "b" << "\n";
    for (double xi = -1.0; xi <= 1.0 + 1e-9; xi += 0.2) {
        double curX = fabs(xi) < 1e-9 ? 0.0 : xi;
        zvd.Fn_b(curX, y, z);
        zvd.Fn_a(curX, y, z);
        cout << setw(8) << curX << setw(15) << zvd.geta() << setw(15) << zvd.getb() << "\n";
    }

    return 0;
}
