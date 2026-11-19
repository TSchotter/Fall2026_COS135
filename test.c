#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <sys/time.h>

#define ROWS 8192
#define COLS 8192
#define SLICE 16  // Number of rows or columns to traverse

typedef struct {
    long minor_faults;
    long major_faults;
    double elapsed_ms;
} Metrics;

void get_snapshot(long *minflt, long *majflt, double *time_ms) {
    struct rusage usage;
    struct timeval tv;

    getrusage(RUSAGE_SELF, &usage);
    *minflt = usage.ru_minflt;
    *majflt = usage.ru_majflt;

    gettimeofday(&tv, NULL);
    *time_ms = (tv.tv_sec * 1000.0) + (tv.tv_usec / 1000.0);
}

Metrics measure_row_major(int (*grid)[COLS]) {
    long start_min, start_maj, end_min, end_maj;
    double start_ms, end_ms;

    get_snapshot(&start_min, &start_maj, &start_ms);

    for (int r = 0; r < SLICE; r++) {
        for (int c = 0; c < COLS; c++) {
            grid[r][c] = r + c;
        }
    }

    get_snapshot(&end_min, &end_maj, &end_ms);

    // Prevent the compiler from optimizing away the writes
    volatile int sink = grid[SLICE - 1][COLS - 1];
    (void)sink;

    Metrics m = {
        .minor_faults = end_min - start_min,
        .major_faults = end_maj - start_maj,
        .elapsed_ms   = end_ms - start_ms
    };
    return m;
}

Metrics measure_col_major(int (*grid)[COLS]) {
    long start_min, start_maj, end_min, end_maj;
    double start_ms, end_ms;

    get_snapshot(&start_min, &start_maj, &start_ms);

    for (int c = 0; c < SLICE; c++) {
        for (int r = 0; r < ROWS; r++) {
            grid[r][c] = r + c;
        }
    }

    get_snapshot(&end_min, &end_maj, &end_ms);

    // Prevent the compiler from optimizing away the writes
    volatile int sink = grid[ROWS - 1][SLICE - 1];
    (void)sink;

    Metrics m = {
        .minor_faults = end_min - start_min,
        .major_faults = end_maj - start_maj,
        .elapsed_ms   = end_ms - start_ms
    };
    return m;
}

int main(void) {
    size_t total_bytes = (size_t)ROWS * COLS * sizeof(int);
    printf("Allocating two %zu MB matrices (%d x %d)...\n\n",
           total_bytes / (1024 * 1024), ROWS, COLS);

    // Allocate two separate uninitialized buffers so demand paging applies equally
    int (*grid_row)[COLS] = malloc(total_bytes);
    int (*grid_col)[COLS] = malloc(total_bytes);

    if (!grid_row || !grid_col) {
        perror("malloc failed");
        free(grid_row);
        free(grid_col);
        return 1;
    }

    Metrics row_res = measure_row_major(grid_row);
    Metrics col_res = measure_col_major(grid_col);

    printf("%-15s | %-14s | %-14s | %-10s\n", "Traversal", "Minor Faults", "Major Faults", "Time (ms)");
    printf("---------------------------------------------------------------\n");
    printf("%-15s | %-14ld | %-14ld | %-10.3f\n",
           "Row-Major", row_res.minor_faults, row_res.major_faults, row_res.elapsed_ms);
    printf("%-15s | %-14ld | %-14ld | %-10.3f\n",
           "Column-Major", col_res.minor_faults, col_res.major_faults, col_res.elapsed_ms);

    free(grid_row);
    free(grid_col);
    return 0;
}