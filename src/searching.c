#include "engine.h"
#include <string.h>

/* Iterative Binary Search: O(log n), requires logs sorted by IP. */
int binary_search_ip(const LogEntry logs[], int n, const char *ip)
{
    int left = 0, right = n - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(logs[mid].ip, ip);
        if (cmp == 0) return mid;
        if (cmp < 0) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

/* Recursive Binary Search: O(log n) time and O(log n) recursion stack. */
int recursive_binary_search_ip(const LogEntry logs[], int left, int right, const char *ip)
{
    if (left > right) return -1;
    {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(logs[mid].ip, ip);
        if (cmp == 0) return mid;
        if (cmp < 0) return recursive_binary_search_ip(logs, mid + 1, right, ip);
        return recursive_binary_search_ip(logs, left, mid - 1, ip);
    }
}
