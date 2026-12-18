#include <app.h>

#define MAX_RECORDS 100
#define TEXT_LEN 80
#define LINE_BUF 256

typedef struct {
    char code[TEXT_LEN];
    char location[TEXT_LEN];
    double temperature;
} Sensor;

int parse_line(const char* line, Sensor* s) {
    char temp[LINE_BUF];
    strncpy(temp, line, LINE_BUF - 1);
    temp[LINE_BUF - 1] = '\0';

    size_t len = strlen(temp);
    while (len > 0 && (temp[len - 1] == '\n' || temp[len - 1] == '\r')) {
        temp[--len] = '\0';
    }
    if (len == 0) return 0;

    char* p1 = strtok(temp, ";");
    char* p2 = strtok(NULL, ";");
    char* p3 = strtok(NULL, ";");
    char* extra = strtok(NULL, ";");

    if (!p1 || !p2 || !p3 || extra) return 0;

    char* endptr;
    double val = strtod(p3, &endptr);
    if (endptr == p3 || *endptr != '\0') return 0;

    strncpy(s->code, p1, TEXT_LEN - 1);
    s->code[TEXT_LEN - 1] = '\0';
    strncpy(s->location, p2, TEXT_LEN - 1);
    s->location[TEXT_LEN - 1] = '\0';
    s->temperature = val;
    return 1;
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
    double t_min, t_max;
    printf("Enter interval bounds [t_min t_max]: ");
    if (scanf("%lf %lf", &t_min, &t_max) != 2 || t_min > t_max) {
        printf("Error: invalid interval.\n");
        return 1;
    }

    FILE* fin = fopen("input.txt", "r");
    if (!fin) {
        printf("Error: could not open input.txt.\n");
        return 1;
    }

    Sensor filtered[MAX_RECORDS];
    char line[LINE_BUF];
    int line_num = 0, count = 0;

    while (fgets(line, LINE_BUF, fin)) {
        line_num++;
        Sensor s;
        if (!parse_line(line, &s)) {
            printf("Warning: skipped invalid line #%d.\n", line_num);
            continue;
        }
        if (s.temperature < t_min || s.temperature > t_max) {
            if (count < MAX_RECORDS) {
                filtered[count++] = s;
            }
        }
    }
    fclose(fin);

    FILE* fout = fopen("output.txt", "w");
    if (!fout) {
        printf("Error: could not create output.txt.\n");
        return 1;
    }

    if (count == 0) {
        printf("No matching records found (all temperatures are within the interval or file is empty).\n");
        fprintf(fout, "0\n");
    }
    else {
        sort_by_temperature(filtered, count);
        for (int i = 0; i < count; i++) {
            fprintf(fout, "%s;%s;%.2f\n", filtered[i].code, filtered[i].location, filtered[i].temperature);
        }
        fprintf(fout, "%d\n", count);
        printf("Processing complete. Wrote %d records to output.txt.\n", count);
    }

    fclose(fout);
    return 0;
}