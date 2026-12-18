#include <app.h>

int main() {
    double a, b, x, F;

    printf("Enter a b x ");
    scanf("%lf %lf %lf", &a, &b, &x);

    if (x <= 0) {
        printf("X should be greater than 0.\n");
        return 1;
    }

    double den = log10(x) + b;
    if (den == 0) {
        printf("Divison with 0 (log10(x) + b = 0).\n");
        return 1;
    }

    F = (pow(x, 0.75) - a * x) / den;

    printf("Answer = %.4lf\n", F);

    return 0;
}