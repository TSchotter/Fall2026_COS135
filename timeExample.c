#include <stdio.h>
#include <time.h>

int main(void) {
    clock_t start = clock();

    // Code to measure
    for (long i = 0; i < 100000000; i++);

    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Elapsed: %.4f seconds\n", seconds);
    return 0;
}