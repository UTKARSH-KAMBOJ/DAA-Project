#include "engine.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int naive_search(const char *text, const char *pattern)
{
    int n = (int)strlen(text), m = (int)strlen(pattern), i, count = 0;
    if (m == 0 || m > n) return 0;
    for (i = 0; i <= n - m; i++) if (strncmp(text + i, pattern, (size_t)m) == 0) count++;
    return count;
}

/* KMP: O(n + m), using LPS preprocessing. */
int kmp_search(const char *text, const char *pattern)
{
    int n = (int)strlen(text), m = (int)strlen(pattern), i = 1, j = 0, count = 0;
    int *lps;
    if (m == 0) return 0;
    lps = calloc((size_t)m, sizeof(int));
    if (lps == NULL) return 0;
    while (i < m) {
        if (pattern[i] == pattern[j]) lps[i++] = ++j;
        else if (j > 0) j = lps[j - 1];
        else lps[i++] = 0;
    }
    i = 0; j = 0;
    while (i < n) {
        if (text[i] == pattern[j]) {
            i++; j++;
            if (j == m) { count++; j = lps[j - 1]; }
        } else if (j > 0) j = lps[j - 1];
        else i++;
    }
    free(lps);
    return count;
}

/* Rabin-Karp: rolling hash; average O(n+m), worst O(nm). */
int rabin_karp_search(const char *text, const char *pattern)
{
    const unsigned long base = 257UL;
    int n = (int)strlen(text), m = (int)strlen(pattern), i, j, count = 0;
    unsigned long hp = 0, ht = 0, power = 1;
    if (m == 0 || m > n) return 0;
    for (i = 0; i < m; i++) {
        hp = hp * base + (unsigned char)pattern[i];
        ht = ht * base + (unsigned char)text[i];
        if (i < m - 1) power *= base;
    }
    for (i = 0; i <= n - m; i++) {
        if (hp == ht) {
            for (j = 0; j < m && text[i + j] == pattern[j]; j++) { }
            if (j == m) count++;
        }
        if (i < n - m) ht = (ht - (unsigned char)text[i] * power) * base + (unsigned char)text[i + m];
    }
    return count;
}

/* Finite-automaton style matcher. For each position, transition state is
 * the length of the longest pattern prefix that is a suffix of processed text.
 * This intentionally exposes the automaton concept for DAA demonstration. */
static int next_state(const char *pattern, int m, int state, unsigned char ch)
{
    int ns, i;
    if (state < m && ch == (unsigned char)pattern[state]) return state + 1;
    for (ns = state; ns > 0; ns--) {
        if ((unsigned char)pattern[ns - 1] != ch) continue;
        for (i = 0; i < ns - 1; i++) {
            if (pattern[i] != pattern[state - ns + 1 + i]) break;
        }
        if (i == ns - 1) return ns;
    }
    return 0;
}

int finite_automaton_search(const char *text, const char *pattern)
{
    int n = (int)strlen(text), m = (int)strlen(pattern), state = 0, count = 0, i;
    if (m == 0) return 0;
    for (i = 0; i < n; i++) {
        state = next_state(pattern, m, state, (unsigned char)text[i]);
        if (state == m) count++;
    }
    return count;
}

/*
 * DAA Algorithm Explorer helper.
 * Uses the same four pattern-matching implementations used by Option 8.
 */
void string_matching_explorer_demo(void)
{
    const char *text = "LOGIN_FAILED PORT_SCAN MALWARE SENSITIVE_ACCESS";
    const char *pattern = "MALWARE";

    printf("\n=== STRING-MATCHING ALGORITHM COMPARISON ===\n");
    printf("Security event stream : %s\n", text);
    printf("Signature             : %s\n", pattern);
    printf("Naive Search          : %d match(es)\n", naive_search(text, pattern));
    printf("Rabin-Karp            : %d match(es)\n", rabin_karp_search(text, pattern));
    printf("KMP                    : %d match(es)\n", kmp_search(text, pattern));
    printf("Finite Automaton       : %d match(es)\n", finite_automaton_search(text, pattern));
    printf("Purpose: compare four required DAA string matchers on the same security signature.\n");
}
