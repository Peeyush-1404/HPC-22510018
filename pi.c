#include <stdio.h>
#include <omp.h>

void calculate_pi(long num_steps) {
    double step_width = 1.0 / (double)num_steps;
    double sum = 0.0;

    double start_time = omp_get_wtime();

    // The 'reduction(+:sum)' clause is essential for both correctness and performance.
    // It creates a private 'sum' for each thread and adds them all at the end.
    #pragma omp parallel for reduction(+:sum)
    for (long i = 0; i < num_steps; i++) {
        double x = (i + 0.5) * step_width;
        sum += 4.0 / (1.0 + x * x);
    }

    double pi = step_width * sum;
    double execution_time = omp_get_wtime() - start_time;
    printf("Steps: %ld, Threads: %d, Pi: %f, Time: %f s\n", num_steps, omp_get_max_threads(), pi, execution_time);
}

int main() {
    int num_threads;

    printf("Enter the number of threads to use: ");
    scanf("%d", &num_threads);
    omp_set_num_threads(num_threads);

    printf("\n--- Analyzing Performance vs. Data Size (Threads fixed at %d) ---\n", num_threads);
    calculate_pi(5000000);       // Small
    calculate_pi(200000000);     // Medium
    calculate_pi(1000000000);    // Large

    printf("\n--- Analyzing Performance vs. Threads (Data Size fixed at 1,000,000,000) ---\n");
    long fixed_steps = 1000000000;
    for (int t = 1; t <= num_threads; t = t * 2) {
        omp_set_num_threads(t);
        calculate_pi(fixed_steps);
    }

    return 0;
}