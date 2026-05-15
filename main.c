#include <stdio.h>
#include "funcs.h"
#include <string.h>

#define EPS1 0.00001
#define EPS2 0.00001

double f1_sub_f2(double x) {
    return f1(x) - f2(x);
}

double f1_sub_f3(double x) {
    return f1(x) - f3(x);
}

// double test_x2(double x) {
//     return x * x;
// }

// double test_four(double x) {
//     (void)x;
//     return 4.0;
// }

// double test_x(double x) {
//     return x;
// }

int main(int argc, char **argv) {
    //test func_root
    // printf("Test root: x^2 = 4 on [0, 3]\n");
    // printf("Expected: 2.000000\n");
    // printf("Result: %.6f\n", root(test_x2, test_four, 0.0, 3.0, EPS1));
    // return 0;
    //test func_integral
    // printf("Test integral: integral of x on [0, 1]\n");
    // printf("Expected: 0.500000\n");
    // printf("Result: %.6f\n", integral(test_x, 0.0, 1.0, EPS2));
    // return 0;

    int need_roots = 0; // 1 => print roots
    int need_iterations = 0; // 1 => print iterations

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--roots") == 0) {
            need_roots = 1;
        } else if (strcmp(argv[i], "--iterations") == 0) {
            need_iterations = 1;
        } else if (strcmp(argv[i], "--help") == 0) {
            printf("Usage: ./prog [--roots] [--iterations] [--help]\n");
            return 0;
        } else {
            printf("Unknown option: %s\n", argv[i]);
            return 1;
        }
    }

    double x13 = root(f1, f3, 1.0, 2.0, EPS1);
    int iter13 = root_iterations;
    double x12 = root(f1, f2, 5.0, 6.0, EPS1);
    int iter12 = root_iterations;
    double x23 = root(f2, f3, 4.0, 5.0, EPS1);
    int iter23 = root_iterations;

    if (need_iterations) {
        printf("iterations x13 = %d\n", iter13);
        printf("iterations x23 = %d\n", iter23);
        printf("iterations x12 = %d\n", iter12);
    }
    
    if (need_roots) {
        printf("x13 = %.6lf\n", x13);
        printf("x23 = %.6lf\n", x23);
        printf("x12 = %.6lf\n", x12);
    }

    double s1 = integral(f1_sub_f3, x13, x23, EPS2);
    double s2 = integral(f1_sub_f2, x23, x12, EPS2);
    double s = s1 + s2;
    printf("%.6lf\n", s);
    return 0;
}