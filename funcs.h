#ifndef FUNCS_H
#define FUNCS_H

extern double f1(double x);
extern double f2(double x);
extern double f3(double x);

double root(double (*f)(double),
            double (*g)(double),
            double a,
            double b,
            double eps);

double integral(double (*f)(double),
                double a,
                double b,
                double eps);

extern int root_iterations;

#endif