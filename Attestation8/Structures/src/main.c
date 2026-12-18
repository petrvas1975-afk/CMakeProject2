#include <app.h>

#define MAX_RECORDS 100
#define TEXT_LEN 80

typedef struct {
    char code[TEXT_LEN];
    char location[TEXT_LEN];
    double temperature;
} Sensor;

void trim_newline(char* s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') {
        s[len - 1] = '\0';
    }
}

int save_to_input_file(const Sensor* arr, int n, const char* filename) {
    FILE* fp = fopen("input.txt", "w");
    if (!fp) {
        return 0;
    }
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%s;%s;%.2f\n", arr[i].code, arr[i].location, arr[i].temperature);
    }
    fclose(fp);
    return 1;
}

int filter_outside_interval(const Sensor* src, int n, double t_min, double t_max, Sensor* dst) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (src[i].temperature < t_min || src[i].temperature > t_max) {
            dst[count++] = src[i];
        }
    }
    return count;
}

void sort_by_temperature(Sensor* arr, int n) {
    for (int i = 1; i < n; i++) {
        Sensor key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].temperature > key.temperature) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main(void) {
    int n;
    Sensor sensors[MAX_RECORDS], filtered[MAX_RECORDS];
    double t_min, t_max;

    printf("Enter number of sensors (1-%d): ", MAX_RECORDS);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_RECORDS) {
        printf("Error: invalid number of records.\n");
        return 1;
    }
    getchar();

    for (int i = 0; i < n; i++) {
        printf("\nSensor #%d\n", i + 1);
        printf("  Code: ");
        fgets(sensors[i].code, TEXT_LEN, stdin);
        trim_newline(sensors[i].code);

        printf("  Location: ");
        fgets(sensors[i].location, TEXT_LEN, stdin);
        trim_newline(sensors[i].location);

        printf("  Temperature: ");
        if (scanf("%lf", &sensors[i].temperature) != 1) {
            printf("Error: invalid temperature.\n");
            return 1;
        }
        getchar();
    }

    if (save_to_input_file(sensors, n, "input.txt")) {
        printf("\nSaved %d records to input.txt.\n", n);
    }
    else {
        printf("\nWarning: could not create input.txt.\n");
    }

    printf("\nEnter interval bounds [t_min t_max]: ");
    if (scanf("%lf %lf", &t_min, &t_max) != 2 || t_min > t_max) {
        printf("Error: invalid interval.\n");
        return 1;
    }

    int count = filter_outside_interval(sensors, n, t_min, t_max, filtered);
    if (count == 0) {
        printf("\nNo sensors found with temperature outside [%.2f, %.2f].\n", t_min, t_max);
        return 0;
    }

    sort_by_temperature(filtered, count);

    printf("\nFiltered and sorted records:\n");
    for (int i = 0; i < count; i++) {
        printf("%s | %s | %.2f\n", filtered[i].code, filtered[i].location, filtered[i].temperature);
    }

    return 0;
}