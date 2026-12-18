#include <app.h>

#define MAX_N 100

// Сума цифр модуля числа
int digit_sum(int value) {
    int n = abs(value);
    int sum = 0;
    if (n == 0) return 0;
    while (n > 0) {
        sum += n % 10;
        n /= 10;
    }
    return sum;
}

int main(void) {
    int n;
    int orig[MAX_N];
    int conv[MAX_N];

    srand((unsigned int)time(NULL));

    printf("Enter size of Allay N (1..%d): ", MAX_N);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_N) {
        printf("Incorrect size of Allay.\n");
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        orig[i] = (rand() % 1999) + 1;
        conv[i] = digit_sum(orig[i]);
    }

    int min_val = conv[0];
    int max_val = conv[0];
    for (int i = 1; i < n; ++i) {
        if (conv[i] < min_val) min_val = conv[i];
        if (conv[i] > max_val) max_val = conv[i];
    }

    printf("\nStart Allay:\n");
    for (int i = 0; i < n; ++i) {
        printf("%d ", orig[i]);
    }

    printf("\n\nTransformed Allay:\n");
    for (int i = 0; i < n; ++i) {
        printf("%d ", conv[i]);
    }

    printf("\n\nMin: %d\n", min_val);
    printf("Max: %d\n", max_val);

    return 0;
}
