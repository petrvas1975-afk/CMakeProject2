#include <app.h>

typedef double (*Func1)(double);
typedef double (*Func2)(double, double);

double f(double x) {
    return x * x + cos(x) - 2.0;
}

double df(double x) {
    return 2.0 * x - sin(x);
}

double phi(double x) {
    // Для x >= 0: sqrt(2 - cos(x)); для x < 0: -sqrt(2 - cos(x))
    double val = sqrt(2.0 - cos(x));
    return (x < 0.0) ? -val : val;
}

// Метод бісекції 
double bisection(double a, double b, double eps, int* iters, int* ok) {
    double fa = f(a);
    double fb = f(b);
    *iters = 0;
    *ok = 1;

    if (fa * fb > 0.0) {
        *ok = 0;
        return NAN;
    }

    while ((b - a) > eps) {
        double m = 0.5 * (a + b);
        double fm = f(m);
        (*iters)++;
        if (fm == 0.0) {
            return m;
        }
        if (fa * fm <= 0.0) {
            b = m;
            fb = fm;
        }
        else {
            a = m;
            fa = fm;
        }
    }
    return 0.5 * (a + b);
}

// Метод простої ітерації 
double fixed_point(double x0, double eps, int* iters, int* ok) {
    const int max_iters = 10000;
    double x = x0;
    *iters = 0;
    *ok = 1;

    for (int i = 1; i <= max_iters; i++) {
        double xn = phi(x);
        (*iters)++;
        if (!isfinite(xn)) {
            *ok = 0;
            return NAN;
        }
        if (fabs(xn - x) < eps) {
            return xn;
        }
        x = xn;
    }
    *ok = 0;
    return x;
}

// Метод хорд (з нерухомим кінцем x_fixed, де f(x_fixed) * f''(x_fixed) > 0) 
double chord(double x_fixed, double x_var, double eps, int* iters, int* ok) {
    const int max_iters = 10000;
    double f_fixed = f(x_fixed);
    double x = x_var;
    *iters = 0;
    *ok = 1;

    for (int i = 1; i <= max_iters; i++) {
        double fx = f(x);
        double denom = fx - f_fixed;
        (*iters)++;
        if (fabs(denom) < 1e-15) {
            *ok = 0;
            return NAN;
        }
        double xn = x - fx * (x - x_fixed) / denom;
        if (fabs(xn - x) < eps) {
            return xn;
        }
        x = xn;
    }
    *ok = 0;
    return x;
}

// Метод дотичних
double newton(double x0, double eps, int* iters, int* ok) {
    const int max_iters = 10000;
    double x = x0;
    *iters = 0;
    *ok = 1;

    for (int i = 1; i <= max_iters; i++) {
        double d = df(x);
        (*iters)++;
        if (fabs(d) < 1e-15) {
            *ok = 0;
            return NAN;
        }
        double xn = x - f(x) / d;
        if (fabs(xn - x) < eps) {
            return xn;
        }
        x = xn;
    }
    *ok = 0;
    return x;
}

//  Метод січних
double secant(double x0, double x1, double eps, int* iters, int* ok) {
    const int max_iters = 10000;
    *iters = 0;
    *ok = 1;

    for (int i = 1; i <= max_iters; i++) {
        double f0 = f(x0);
        double f1 = f(x1);
        double denom = f1 - f0;
        (*iters)++;
        if (fabs(denom) < 1e-15) {
            *ok = 0;
            return NAN;
        }
        double x2 = x1 - f1 * (x1 - x0) / denom;
        if (fabs(x2 - x1) < eps) {
            return x2;
        }
        x0 = x1;
        x1 = x2;
    }
    *ok = 0;
    return x1;
}

static void print_row(const char* method, double root, int iters, int ok) {
    if (ok) {
        printf("  %-18s x = %12.8f   |f(x)| = %.2e   iters = %3d\n",
            method, root, fabs(f(root)), iters);
    }
    else {
        printf("  %-18s didn't get along\n", method);
    }
}

static void test_root(const char* label, double a, double b,
    double x_fixed, double x_var,
    double x_init_fp, double x_init_newton,
    double eps) {
    int it = 0, ok = 0;
    double r;

    printf("\n--- %s, interval [%.1f, %.1f], eps = %.0e ---\n", label, a, b, eps);

    r = bisection(a, b, eps, &it, &ok);
    print_row("Bisection", r, it, ok);

    r = fixed_point(x_init_fp, eps, &it, &ok);
    print_row("Simple iteration", r, it, ok);

    r = chord(x_fixed, x_var, eps, &it, &ok);
    print_row("Chord", r, it, ok);

    r = newton(x_init_newton, eps, &it, &ok);
    print_row("Tangents", r, it, ok);

    r = secant(a, b, eps, &it, &ok);
    print_row("Secants", r, it, ok);
}

int main(void) {
    const double eps_list[] = { 1e-2, 1e-4, 1e-6 };
    const int n_eps = (int)(sizeof(eps_list) / sizeof(eps_list[0]));

    printf("Equation: x^2 + cos(x) - 2 = 0 (variant 8)\n");
    printf("Areas of localization: [-2, -1] та [1, 2]\n");

    for (int i = 0; i < n_eps; i++) {
        double eps = eps_list[i];

        test_root("Root x1", -2.0, -1.0, -2.0, -1.0, -1.5, -2.0, eps);

        test_root("Root x2", 1.0, 2.0, 2.0, 1.0, 1.5, 2.0, eps);
    }

    return 0;
}