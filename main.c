#include <stdio.h>
#include "funcs.h"
#include <string.h>
#include <stdlib.h>

#define EPS1 0.00001
#define EPS2 0.00001

double f1_sub_f2(double x) {
    return f1(x) - f2(x);
}

double f1_sub_f3(double x) {
    return f1(x) - f3(x);
}

double (*get_func_from_num(int num))(double) {
    switch (num) {
    case 1:
        return f1;
    case 2:
        return f2;
    case 3:
        return f3;
    default:
        return NULL;
    }
}

int main(int argc, char **argv) {
    int need_roots = 0; // 1 => print roots
    int need_iterations = 0; // 1 => print iterations

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--roots") == 0) {
            need_roots = 1;
        } else if (strcmp(argv[i], "--iterations") == 0) {
            need_iterations = 1;
        } else if (strcmp(argv[i], "--test-root") == 0) {
            if (argc == 7) { // check for 5 args after --test-root
                int f_num = atoi(argv[2]);
                int g_num = atoi(argv[3]);
                double a = atof(argv[4]);
                double b = atof(argv[5]);
                double eps = atof(argv[6]);

                double (*f)(double) = get_func_from_num(f_num);
                double (*g)(double) = get_func_from_num(g_num);
                if (f == NULL || g == NULL) {
                    printf("Wrong number of func\n");
                    return 1;
                }

                double res = root(f, g, a, b, eps);
                printf("root = %lf\n", res);
                printf("iterations = %d\n", root_iterations);
                return 0;
            } else {
                printf("Wrong number of arguments\n");
                return 1;
            }
        } else if (strcmp(argv[i], "--test-integral") == 0) {
            if (argc == 6) { // check for 4 args after --test-integral
                int f_num = atoi(argv[2]);
                double a = atof(argv[3]);
                double b = atof(argv[4]);
                double eps = atof(argv[5]);

                double (*f)(double) = get_func_from_num(f_num);
                if (f == NULL) {
                    printf("Wrong number of func\n");
                    return 1;
                }

                double res = integral(f, a, b, eps);
                printf("integral = %lf\n", res);
                return 0;
            } else {
                printf("Wrong number of arguments\n");
                return 1;
            }
        } else if (strcmp(argv[i], "--help") == 0) {
            printf("./program\n");
            printf("./program [--roots]\n");
            printf("./program [--iterations]\n");
            printf("./program [--test-root] f g a b eps\n");
            printf("./program [--test-integral] f a b eps\n");
            printf("./program [--help]\n\n");
            printf("Functions numbers:\n");
            printf("1 = f1\n");
            printf("2 = f2\n");
            printf("3 = f3\n");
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