#include <stdio.h>
#include "funcs.h"

#define EPS1 0.00001
#define EPS2 0.00001

double f1_sub_f2(double x) {
    return f1(x) - f2(x);
}

double f1_sub_f3(double x) {
    return f1(x) - f3(x);
}

int 
main() {
    double x13 = root(f1, f3, 1.0, 2.0, EPS1);
    double x12 = root(f1, f2, 5.0, 6.0, EPS1);
    double x23 = root(f2, f3, 4.0, 5.0, EPS1);
    
    printf("x13 = %.6lf\n", x13);
    printf("x23 = %.6lf\n", x23);
    printf("x12 = %.6lf\n", x12);

    double s1 = integral(f1_sub_f3, x13, x23, EPS2);
    double s2 = integral(f1_sub_f2, x23, x12, EPS2);
    double s = s1 + s2;
    printf("%.6lf\n", s);
    return 0;
}