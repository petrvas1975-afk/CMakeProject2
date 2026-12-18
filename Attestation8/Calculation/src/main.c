#include <app.h>

int calculate_z(double x, double y, double* result) {
    double s = sin(x - y);
    double arg = fabs(x * y);
    if (!isfinite(s) || !isfinite(arg)) {
        return 0;
    }
    *result = s * s + sqrt(arg);
    return isfinite(*result);
}

int main(void) {
    double x, y, z;

    printf("Enter real numbers x and y (angles in radians): ");
    if (scanf("%lf %lf", &x, &y) != 2) {
        printf("Error: invalid input.\n");
        return 1;
    }

    if (!calculate_z(x, y, &z)) {
        printf("Error: invalid arguments or overflow.\n");
        return 1;
    }

    printf("Result: z = %.6f\n", z);
    return 0;
}