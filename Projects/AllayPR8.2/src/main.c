#include <app.h>

// Площа трикутника за формулою Герона; -1.0, якщо трикутник не існує
double triangle_area(double a, double b, double c) {
    if (a <= 0.0 || b <= 0.0 || c <= 0.0) return -1.0;
    if (a + b <= c || a + c <= b || b + c <= a) return -1.0;
    double p = (a + b + c) / 2.0;
    double under_root = p * (p - a) * (p - b) * (p - c);
    if (under_root <= 0.0) return -1.0;
    return sqrt(under_root);
}

int main(void) {
    int m, n;

    srand((unsigned int)time(NULL));

    printf("Enter size of Matrix M and N: ");
    if (scanf("%d %d", &m, &n) != 2 || m <= 0 || n <= 0) {
        printf("Incorrect size of Matrix.\n");
        return 1;
    }

    double** a = (double**)malloc((size_t)m * sizeof(double*));
    if (!a) {
        printf("Memory allocation error.\n");
        return 1;
    }
    for (int i = 0; i < m; ++i) {
        a[i] = (double*)malloc((size_t)n * sizeof(double));
        if (!a[i]) {
            for (int k = 0; k < i; ++k) free(a[k]);
            free(a);
            printf("Memory allocation error.\n");
            return 1;
        }
    }

    int total = m * n;
    double* f = (double*)malloc((size_t)total * sizeof(double));
    if (!f) {
        for (int i = 0; i < m; ++i) free(a[i]);
        free(a);
        printf("Memory allocation error.\n");
        return 1;
    }

    printf("\nMatrix a[%d][%d]:\n", m, n);
    int idx = 0;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            a[i][j] = (double)((rand() % 30) + 1); /* 1..30 */
            f[idx++] = a[i][j];
            printf("%6.1f ", a[i][j]);
        }
        printf("\n");
    }

    double best_area = -1.0;
    int best_i = -1, best_j = -1, best_k = -1;

    for (int i = 0; i < total; ++i) {
        for (int j = i + 1; j < total; ++j) {
            for (int k = j + 1; k < total; ++k) {
                double area = triangle_area(f[i], f[j], f[k]);
                if (area > best_area) {
                    best_area = area;
                    best_i = i;
                    best_j = j;
                    best_k = k;
                }
            }
        }
    }

    if (best_area < 0.0) {
        printf("\nNo triplet of elements forms a triangle..\n");
    }
    else {
        printf("\nMax S triangle: %.4f\n", best_area);
        printf("Sides (indexes f: %d, %d, %d): %.1f, %.1f, %.1f\n",
            best_i, best_j, best_k, f[best_i], f[best_j], f[best_k]);
    }

    free(f);
    for (int i = 0; i < m; ++i) free(a[i]);
    free(a);

    return 0;
}
