#include <app.h>

#define MAX_N 100

int insert_after_even(const int* src, int n, int k, int* dst) {
    int out_len = 0;
    const int* p = src;
    const int* end = src + n;

    // Loop implemented using pointer arithmetic
    while (p < end) {
        *(dst + out_len++) = *p;
        if (*p % 2 == 0) {
            *(dst + out_len++) = k;
        }
        p++;
    }
    return out_len;
}

void print_array(const int* arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", *(arr + i));
    }
    printf("\n");
}

int main(void) {
    int n, k;
    int arr[MAX_N];
    int result[MAX_N * 2]; // In the worst case, all elements are even

    printf("Enter array size n (1-%d): ", MAX_N);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_N) {
        printf("Error: invalid array size.\n");
        return 1;
    }

    printf("Enter %d integer elements:\n", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", arr + i) != 1) {
            printf("Error: invalid element value.\n");
            return 1;
        }
    }

    printf("Enter value k to insert: ");
    if (scanf("%d", &k) != 1) {
        printf("Error: invalid value for k.\n");
        return 1;
    }

    int new_n = insert_after_even(arr, n, k, result);

    printf("Original array: ");
    print_array(arr, n);
    printf("Result array:   ");
    print_array(result, new_n);

    return 0;
}
