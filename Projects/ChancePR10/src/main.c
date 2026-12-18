#include <app.h>

// Обчислює імовірність появи числа target у масиві arr розміру n
double find_probability(const int arr[], int n, int target) {
    if (n <= 0) {
        return 0.0; // ОДЗ
    }

    int count = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            count++;
        }
    }

    return (double)count / n;
}

int main(void) {
    int arr[] = { 3, 7, 2, 7, 5, 7, 1, 4, 2, 7 };
    int n = (int)(sizeof(arr) / sizeof(arr[0]));
    int target;

    printf("Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nEnter a number for searching: ");
    if (scanf("%d", &target) != 1) {
        printf("Input error.\n");
        return 1;
    }

    double p = find_probability(arr, n, target);
    printf("Chance of number %d: %.4f (%.2f%%)\n", target, p, p * 100.0);

    return 0;
}