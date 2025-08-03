#include <stdio.h>
#include <omp.h>
#include <stdlib.h> // For malloc

void vector_scalar_add(long n, int scalar) {
    // Dynamically allocate memory for large vectors
    float *A = (float*)malloc(n * sizeof(float));
    float *C = (float*)malloc(n * sizeof(float));

    // Initialize the vector with some data
    for (long i = 0; i < n; i++) {
        A[i] = i * 1.5f;
    }

    double start_time = omp_get_wtime();

    // The 'parallel for' clause splits the loop iterations among threads.
    // A, C, n, and scalar are implicitly 'shared' among threads.
    // The loop counter 'i' is implicitly 'private' to each thread.
    #pragma omp parallel for
    for (long i = 0; i < n; i++) {
        C[i] = A[i] + scalar;
    }

    double execution_time = omp_get_wtime() - start_time;
    printf("Data Size (n): %ld, Threads: %d, Time: %f s\n", n, omp_get_max_threads(), execution_time);

    // Free the memory
    free(A);
    free(C);
}

int main() {
    int num_threads;

    printf("Enter the number of threads to use: ");
    scanf("%d", &num_threads);
    omp_set_num_threads(num_threads);

    printf("\n--- Analyzing Performance vs. Data Size (Threads fixed at %d) ---\n", num_threads);
    vector_scalar_add(100000, 10);      // Small
    vector_scalar_add(5000000, 10);      // Medium
    vector_scalar_add(200000000, 10);    // Large

    printf("\n--- Analyzing Performance vs. Threads (Data Size fixed at 200,000,000) ---\n");
    long fixed_n = 200000000;
    for (int t = 1; t <= num_threads; t = t * 2) {
        omp_set_num_threads(t);
        vector_scalar_add(fixed_n, 10);
    }
    
    return 0;
}