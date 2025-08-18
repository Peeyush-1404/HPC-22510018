// Execution with 10 threads took 0.193000 seconds.
// Fibonacci(40) = 102334155
#include <stdio.h>
#include <omp.h>


long long fib(int n) {
    // Base cases for the recursion
    if (n < 2) {
        return n;
    }

    // For smaller values, the overhead of creating tasks is not worth it.
    // We compute them sequentially. This value can be tuned.
    if (n < 38) {
        return fib(n - 1) + fib(n - 2);
    }

    long long res1, res2;

    // Create a task for the first recursive call, fib(n-1)
    // The 'shared(res1)' clause specifies that the 'res1' variable in the
    // parent scope will be written to by this task.
    #pragma omp task shared(res1)
    res1 = fib(n - 1);

    // Create a second task for fib(n-2)
    #pragma omp task shared(res2)
    res2 = fib(n - 2);

    // This is the essential synchronization point.
    // The program will PAUSE here until both of the tasks above are complete.
    #pragma omp taskwait

    return res1 + res2;
}

int main() {
    int n, num_threads;
    long long result;
    double start_time;

    printf("Enter the Fibonacci number to compute (e.g., 40-45 for a good test): ");
    scanf("%d", &n);

    printf("Enter the number of threads to use: ");
    scanf("%d", &num_threads);
    omp_set_num_threads(num_threads);

    start_time = omp_get_wtime();

    // The main parallel region. One thread will start creating the tasks.
    #pragma omp parallel
    {
        // Use 'single' to ensure only one thread kicks off the initial task creation.
        // The 'nowait' is an optimization, as there's no code after this block.
        #pragma omp single nowait
        result = fib(n);
    }

    double time_taken = omp_get_wtime() - start_time;

    printf("\nFibonacci(%d) = %lld\n", n, result);
    printf("Execution with %d threads took %f seconds.\n", num_threads, time_taken);

    return 0;
}