#include <stdio.h>
#include <stdlib.h> // For qsort
#include <omp.h>

// Comparison function for qsort (ascending)
int compare_asc(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

// Comparison function for qsort (descending)
int compare_desc(const void *a, const void *b) {
    return (*(int*)b - *(int*)a);
}

int main() {
    // Using the original small vectors
    int v1[] = {1, 2, 6, 5, 4};
    int v2[] = {3, 4, 7, 8, 9};
    int n = sizeof(v1) / sizeof(v1[0]);
    
    long long int dot_product = 0;
    int num_threads;
    double start_time, time_taken;

    // --- Get user input for threads ---
    printf("Enter the number of threads to use: ");
    scanf("%d", &num_threads);
    omp_set_num_threads(num_threads);

    // 1. Sort v1 in ascending order
    qsort(v1, n, sizeof(int), compare_asc);
    
    // 2. Sort v2 in descending order
    qsort(v2, n, sizeof(int), compare_desc);

    printf("\nCalculating dot product with %d threads...\n", num_threads);

    // --- Time the parallel calculation ---
    start_time = omp_get_wtime();

    #pragma omp parallel for reduction(+:dot_product)
    for (int i = 0; i < n; i++) {
        dot_product += (long long int)v1[i] * v2[i];
    }

    time_taken = omp_get_wtime() - start_time;

    printf("Minimum Scalar Product: %lld\n", dot_product);
    printf("Parallel calculation took: %f seconds\n", time_taken);

    return 0;
}