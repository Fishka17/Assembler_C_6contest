#include <math.h>
#include "funcs.h"

int root_interations = 0;

double root(double (*f)(double), double (*g)(double), double a, double b, double eps) {
    root_interations = 0;

    double q_a = f(a) - g(a);
    double q_b = f(b) - g(b);

    if (fabs(q_a) < eps) {
        return a;
    }
    if (fabs(q_b) < eps) {
        return b;
    }

    if (q_a * q_b > 0) {
        return NAN;
    }

    while (fabs(a - b) >= eps) {
        ++root_interations;
        double mid = (a + b) / 2;
        double q_mid = f(mid) - g(mid);

        if (fabs(q_mid) < eps) {
            return mid;
        }
        if (q_a * q_mid < 0) {
            // root between a and mid
            b = mid;
            q_b = q_mid;
        } else {
            // root between mid and b
            a = mid;
            q_a = q_mid;
        }
    }
    return (a + b) / 2;
}