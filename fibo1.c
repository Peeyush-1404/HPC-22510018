#include <stdio.h>
#include <omp.h>
#include <stdlib.h>

int main() {
    int n, num_threads;
    double start_time, execution_time;

    // --- Get user input for n and threads ---
    printf("Enter the Fibonacci number to compute (e.g., 40-45): ");
    scanf("%d", &n);

    printf("Enter the number of threads to use: ");
    scanf("%d", &num_threads);
    omp_set_num_threads(num_threads);

    // Allocate memory after getting n
    long long *fib_array = malloc(sizeof(long long) * (n + 1));
    // Initialize all to 0 to make the check inside the loop work
    for(int i = 0; i <= n; i++) {
        fib_array[i] = 0;
    }
    fib_array[1] = 1;

    printf("\nCalculating Fibonacci(%d) with %d threads (using critical section)...\n", n, num_threads);

    // --- Time the parallel execution ---
    start_time = omp_get_wtime();

    #pragma omp parallel
    {
        for (int i = 2; i <= n; i++) {
            // The 'critical' section ensures only one thread can be in here at a time.
            #pragma omp critical
            {
                if (fib_array[i] == 0) {
                    fib_array[i] = fib_array[i - 1] + fib_array[i - 2];
                }
            }
        }
    }

    execution_time = omp_get_wtime() - start_time;

    printf("Result: %lld\n", fib_array[n]);
    printf("Execution Time: %f seconds\n", execution_time);

    free(fib_array);
    return 0;
}