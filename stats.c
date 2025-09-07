#include <stdio.h>
#include <stdlib.h>

int cmp_ints(const void *a, const void *b) {
    int ia = *(const int*)a;
    int ib = *(const int*)b;
    return (ia > ib) - (ia < ib);
}

double mean(const int *arr, int n) {
    long long sum = 0;
    for (int i = 0; i < n; i++) sum += arr[i];
    return (n == 0) ? 0.0 : (double)sum / n;
}

double median(int *arr, int n) {
    if (n == 0) return 0.0;
    qsort(arr, n, sizeof(int), cmp_ints);
    if (n % 2 == 1) return arr[n/2];
    return (arr[n/2 - 1] + arr[n/2]) / 2.0;
}

int find_modes(const int *sorted, int n, int *modes) {
    if (n == 0) return 0;
    int max_count = 1, current_count = 1;
    for (int i = 1; i < n; i++) {
        if (sorted[i] == sorted[i-1]) current_count++;
        else { if (current_count > max_count) max_count = current_count; current_count = 1; }
    }
    if (current_count > max_count) max_count = current_count;

    int mode_count = 0;
    current_count = 1;
    for (int i = 1; i < n; i++) {
        if (sorted[i] == sorted[i-1]) current_count++;
        else {
            if (current_count == max_count) modes[mode_count++] = sorted[i-1];
            current_count = 1;
        }
    }
    if (current_count == max_count) modes[mode_count++] = sorted[n-1];
    return mode_count;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <list of integers>\\n", argv[0]);
        return 0;
    }
    int n = argc - 1;
    int *arr = malloc(n * sizeof(int));
    int *copy = malloc(n * sizeof(int));
    int *sorted = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        arr[i] = atoi(argv[i+1]);
        copy[i] = arr[i];
        sorted[i] = arr[i];
    }

    double m = mean(arr, n);
    double med = median(copy, n);

    qsort(sorted, n, sizeof(int), cmp_ints);
    int *modes = malloc(n * sizeof(int));
    int mode_count = find_modes(sorted, n, modes);

    printf("Input: ");
    for (int i = 0; i < n; i++) printf("%d%s", arr[i], (i==n-1)? "": " ");
    printf("\\n");
    printf("Mean: %.3f\\n", m);
    printf("Median: %.3f\\n", med);
    printf("Mode(s): ");
    for (int i = 0; i < mode_count; i++) printf("%d%s", modes[i], (i==mode_count-1)? "": " ");
    printf("\\n");

    free(arr); free(copy); free(sorted); free(modes);
    return 0;
}