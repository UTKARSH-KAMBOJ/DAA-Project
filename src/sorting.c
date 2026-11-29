#include "engine.h"
#include <stdlib.h>
#include <string.h>

/* MERGE SORT - Divide and Conquer
 * Purpose: sort security logs by IP address.
 * Time: O(n log n) best/average/worst. Extra space: O(n).
 */
static void merge(LogEntry logs[], int left, int mid, int right)
{
    int n1 = mid - left + 1, n2 = right - mid;
    int i = 0, j = 0, k = left;
    LogEntry *L = malloc((size_t)n1 * sizeof(LogEntry));
    LogEntry *R = malloc((size_t)n2 * sizeof(LogEntry));
    if (L == NULL || R == NULL) { free(L); free(R); return; }

    for (i = 0; i < n1; i++) L[i] = logs[left + i];
    for (j = 0; j < n2; j++) R[j] = logs[mid + 1 + j];
    i = 0; j = 0;
    while (i < n1 && j < n2) {
        logs[k++] = strcmp(L[i].ip, R[j].ip) <= 0 ? L[i++] : R[j++];
    }
    while (i < n1) logs[k++] = L[i++];
    while (j < n2) logs[k++] = R[j++];
    free(L); free(R);
}

void merge_sort(LogEntry logs[], int left, int right)
{
    int mid;
    if (left >= right) return;
    mid = left + (right - left) / 2;
    merge_sort(logs, left, mid);
    merge_sort(logs, mid + 1, right);
    merge(logs, left, mid, right);
}

/* QUICK SORT - Divide and Conquer
 * Average: O(n log n), worst: O(n^2), average stack: O(log n).
 */
static void swap_log(LogEntry *a, LogEntry *b)
{
    LogEntry temp = *a; *a = *b; *b = temp;
}

static int partition_logs(LogEntry logs[], int low, int high)
{
    LogEntry pivot = logs[high];
    int i = low - 1, j;
    for (j = low; j < high; j++) {
        if (strcmp(logs[j].ip, pivot.ip) <= 0) {
            i++;
            swap_log(&logs[i], &logs[j]);
        }
    }
    swap_log(&logs[i + 1], &logs[high]);
    return i + 1;
}

void quick_sort(LogEntry logs[], int low, int high)
{
    if (low < high) {
        int pivot = partition_logs(logs, low, high);
        quick_sort(logs, low, pivot - 1);
        quick_sort(logs, pivot + 1, high);
    }
}
