#include <math.h>
#include "funcs.h"

// Calculates the integral according to the formula of rectangles with 
// a fixed number of segments n.
static double rect_integral(double (*f)(double), double a, double b, int n) {
    double h = (b - a) / n; // count step
    double sum = 0;
    for (int i = 0; i < n; ++i) {
        double x = a + h * (i + 0.5); // take middle
        sum += f(x);
    }
    return sum * h;
}
#ifdef RECTANGLE_METHOD
double integral(double (*f)(double), double a, double b, double eps) {
    int n = 1;
    double prev = rect_integral(f, a, b, n);

    n *= 2;
    double cur = rect_integral(f, a, b, n);
    while (fabs(cur - prev) > eps) {
        prev = cur;
        n *= 2;
        cur = rect_integral(f, a, b, n);
    }

    return cur;
}
#endif