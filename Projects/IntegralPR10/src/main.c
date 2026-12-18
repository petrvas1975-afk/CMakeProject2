#include <app.h>

typedef double (*Func)(double);
typedef double (*QuadMethod)(Func, double, double, int);

// Підінтегральна функція для 8 варіанту
double f(double x) {
    return exp(0.5 * x) * cos(2.0 * x);
}

// Первісна для точного аналітичного розв'язку 
double F(double x) {
    return exp(0.5 * x) * (2.0 * cos(2.0 * x) + 8.0 * sin(2.0 * x)) / 17.0;
}

// Метод лівих прямокутників
double rect_left(Func func, double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += func(a + i * h);
    }
    return sum * h;
}

// Метод правих прямокутників 
double rect_right(Func func, double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0.0;
    for (int i = 1; i <= n; i++) {
        sum += func(a + i * h);
    }
    return sum * h;
}

// Метод центральних (середніх) прямокутників
double rect_mid(Func func, double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += func(a + (i + 0.5) * h);
    }
    return sum * h;
}

// Метод трапецій
double trapezoid(Func func, double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0.5 * (func(a) + func(b));
    for (int i = 1; i < n; i++) {
        sum += func(a + i * h);
    }
    return sum * h;
}

// Метод парабол (Сімпсона). n має бути парним
double simpson(Func func, double a, double b, int n) {
    if (n % 2 != 0) n++;
    double h = (b - a) / n;
    double sum = func(a) + func(b);
    for (int i = 1; i < n; i++) {
        double weight = (i % 2 == 0) ? 2.0 : 4.0;
        sum += weight * func(a + i * h);
    }
    return sum * h / 3.0;
}

// Адаптивне обчислення з правилом Рунге 
double integrate_adaptive(QuadMethod method, Func func, double a, double b,
    double eps, int order, int* final_n) {
    const int max_n = 1 << 20; 
    int n = (order == 4) ? 4 : 2;
    double denom = pow(2.0, order) - 1.0;

    double I_prev = method(func, a, b, n);
    double I_curr = I_prev;

    while (n < max_n) {
        n *= 2;
        I_curr = method(func, a, b, n);
        double err_est = fabs(I_curr - I_prev) / denom;
        if (err_est < eps) {
            *final_n = n;
            return I_curr;
        }
        I_prev = I_curr;
    }

    *final_n = n;
    return I_curr;
}
// Порядок точності p для оцінки Рунге 
typedef struct {
    const char* name;
    QuadMethod method;
    int order; 
} MethodInfo;

int main(void) {
    const double a = 0.0;
    const double b = 4.0;
    const double eps = 1e-3;
    const double exact = F(b) - F(a);

    MethodInfo methods[] = {
        { "Left rectangles",   rect_left,  1 },
        { "Right rectangles",  rect_right, 1 },
        { "Middle rectangles", rect_mid,  2 },
        { "Trapezoids",              trapezoid,  2 },
        { "Parabolas (Simpson)",    simpson,    4 }
    };
    const int count = (int)(sizeof(methods) / sizeof(methods[0]));

    printf("Integral (Variant 8): int_0^4 e^(x/2) * cos(2x) dx\n");
    printf("Accuracy eps = %.0e\n", eps);
    printf("Precise analytical value: %.8f\n\n", exact);

    printf("%-24s | %12s | %11s | %8s\n",
        "Method", "Result", "Mistake", "n");
    printf("-----------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        int n = 0;
        double res = integrate_adaptive(methods[i].method, f, a, b,
            eps, methods[i].order, &n);
        printf("%-24s | %12.8f | %11.3e | %8d\n",
            methods[i].name, res, fabs(res - exact), n);
    }

    return 0;
}