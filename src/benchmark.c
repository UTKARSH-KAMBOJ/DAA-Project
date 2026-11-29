#include "engine.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static double elapsed_ms(clock_t start, clock_t end) { return 1000.0 * (double)(end - start) / CLOCKS_PER_SEC; }

void run_benchmarks(const LogEntry logs[], int n)
{
    const int sizes[] = {100, 1000, 10000};
    const int size_count = 3;
    int s;
    printf("\n===================== DAA ALGORITHM BENCHMARK =====================\n");
    printf("Loaded dataset records: %d\n", n);
    printf("Synthetic copies are used only to test scalability.\n\n");
    printf("SORTING SCALABILITY (IP field)\n");
    printf("%-10s %-16s %-16s\n", "Records", "Merge Sort(ms)", "Quick Sort(ms)");
    printf("------------------------------------------------\n");
    for (s = 0; s < size_count; s++) {
        int size = sizes[s], i;
        LogEntry *a = malloc((size_t)size * sizeof(LogEntry));
        LogEntry *b = malloc((size_t)size * sizeof(LogEntry));
        clock_t st, en; double tm, tq;
        if (a == NULL || b == NULL) { free(a); free(b); continue; }
        for (i = 0; i < size; i++) a[i] = logs[i % n];
        memcpy(b, a, (size_t)size * sizeof(LogEntry));
        st = clock(); merge_sort(a, 0, size - 1); en = clock(); tm = elapsed_ms(st, en);
        st = clock(); quick_sort(b, 0, size - 1); en = clock(); tq = elapsed_ms(st, en);
        printf("%-10d %-16.3f %-16.3f\n", size, tm, tq);
        free(a); free(b);
    }

    {
        LogEntry *sorted = malloc((size_t)n * sizeof(LogEntry));
        const char *target = logs[n / 2].ip;
        clock_t st, en; double ti, tr;
        if (sorted != NULL) {
            memcpy(sorted, logs, (size_t)n * sizeof(LogEntry)); merge_sort(sorted, 0, n - 1);
            st = clock(); (void)binary_search_ip(sorted, n, target); en = clock(); ti = elapsed_ms(st, en);
            st = clock(); (void)recursive_binary_search_ip(sorted, 0, n - 1, target); en = clock(); tr = elapsed_ms(st, en);
            printf("\nBINARY SEARCH COMPARISON (target %s)\n", target);
            printf("Iterative: %.6f ms\nRecursive: %.6f ms\n", ti, tr);
            free(sorted);
        }
    }

    {
        const char *pattern = "malware"; int i;
        int counts[4] = {0}; double times[4]; clock_t st, en;
        for (int alg = 0; alg < 4; alg++) {
            st = clock();
            for (i = 0; i < n; i++) {
                char text[512]; snprintf(text, sizeof(text), "%s %s %s %s", logs[i].ip, logs[i].user, logs[i].event, logs[i].detail);
                if (alg == 0) counts[alg] += naive_search(text, pattern);
                else if (alg == 1) counts[alg] += rabin_karp_search(text, pattern);
                else if (alg == 2) counts[alg] += kmp_search(text, pattern);
                else counts[alg] += finite_automaton_search(text, pattern);
            }
            en = clock(); times[alg] = elapsed_ms(st, en);
        }
        printf("\nSTRING MATCHING (pattern: malware)\n");
        printf("%-20s %-10s %-12s\n", "Algorithm", "Matches", "Time(ms)");
        printf("Naive                %-10d %.6f\n", counts[0], times[0]);
        printf("Rabin-Karp           %-10d %.6f\n", counts[1], times[1]);
        printf("KMP                  %-10d %.6f\n", counts[2], times[2]);
        printf("Finite Automaton     %-10d %.6f\n", counts[3], times[3]);
    }
    printf("\nBenchmark completed. Compare empirical timing with theoretical complexity.\n");
    printf("===================================================================\n");
}
