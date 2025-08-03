#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define MAX_SIZE 2000

// Using static to avoid stack overflow for large matrices
static int A[MAX_SIZE][MAX_SIZE];
static int B[MAX_SIZE][MAX_SIZE];
static int C[MAX_SIZE][MAX_SIZE];

void matrix_add(int size) {
    // Initialize matrices
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            A[i][j] = i + j;
            B[i][j] = i - j;
        }
    }

    double start_time = omp_get_wtime();

    // The collapse(2) clause merges the two nested loops into one logical loop,
    // which is then parallelized. This provides more work for the threads.
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }

    double time = omp_get_wtime() - start_time;
    printf("Size: %d, Threads: %d, Time: %f s\n", size, omp_get_max_threads(), time);
}

int main() {
    int sizes[] = {250, 500, 750, 1000, 2000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    for (int i = 0; i < num_sizes; i++) {
        printf("\n--- Matrix Size %d x %d ---\n", sizes[i], sizes[i]);
        for (int t = 1; t <= 8; t *= 2) {
            omp_set_num_threads(t);
            matrix_add(sizes[i]);
        }
    }
    return 0;
}