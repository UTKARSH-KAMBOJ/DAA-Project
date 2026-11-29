#include "engine.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

static int read_int_prompt(const char *prompt, int *value)
{
    char line[128];
    char extra;
    if (prompt != NULL) printf("%s", prompt);
    if (fgets(line, sizeof(line), stdin) == NULL) return 0;
    return sscanf(line, " %d %c", value, &extra) == 1;
}

static int read_text_prompt(const char *prompt, char *out, size_t size)
{
    size_t len;
    if (prompt != NULL) printf("%s", prompt);
    if (fgets(out, (int)size, stdin) == NULL) return 0;
    len = strlen(out);
    while (len > 0 && (out[len - 1] == '\n' || out[len - 1] == '\r')) out[--len] = '\0';
    return len > 0;
}

static void print_menu(int n, const char *file)
{
    printf("\n==============================================================\n");
    printf("       CYBERSECURITY LOG THREAT DETECTION ENGINE (C17)\n");
    printf("==============================================================\n");
    printf("Dataset: %-28s Records: %d\n", n > 0 ? file : "NOT LOADED", n);
    printf("--------------------------------------------------------------\n");
    printf("1  Load logs\n2  Display logs\n3  Detect threats\n4  Search IP\n5  Sort logs\n");
    printf("6  Attack graph analysis\n7  Optimize security response\n8  Pattern/signature search\n");
    printf("9  Run full DAA benchmark & comparison\n10 Export alerts & analysis report\n");
    printf("11 DAA Algorithm Explorer (viva / individual demonstrations)\n0  Exit\n");
}

static void print_threats(const LogEntry logs[], int n, Alert alerts[])
{
    int m, i;
    if (n <= 0) { printf("\nNo logs loaded. Choose option 1 first.\n"); return; }
    m = detect_threats(logs, n, alerts, MAX_ALERTS);
    security_overview(logs, n);
    printf("\n================ THREAT DETECTION RESULT ================\n");
    if (m == 0) { printf("No suspicious activity detected.\n"); return; }
    for (i = 0; i < m; i++) {
        printf("\nIP Address   : %s\nThreat Level : %s\nThreat Score : %d/100\n", alerts[i].ip, alerts[i].type, alerts[i].score);
        printf("Evidence     : %s\n", alerts[i].explanation);
        printf("Action       : %s\n", alerts[i].score >= 75 ? "BLOCK IP AND INVESTIGATE HOST" : "REVIEW AND MONITOR HOST");
    }
    printf("=========================================================\n");
    simulate_containment(logs, n, alerts, m);
}

static void sort_logs_ui(LogEntry logs[], int n)
{
    int choice; clock_t start, end;
    if (n <= 0) { printf("\nNo logs loaded. Choose option 1 first.\n"); return; }
    printf("\n========== SORT SECURITY LOGS ==========\n1. Merge Sort\n2. Quick Sort\n");
    if (!read_int_prompt("Select algorithm: ", &choice)) { printf("Invalid input.\n"); return; }
    start = clock();
    if (choice == 1) merge_sort(logs, 0, n - 1);
    else if (choice == 2) quick_sort(logs, 0, n - 1);
    else { printf("Invalid algorithm choice.\n"); return; }
    end = clock();
    printf("\nAlgorithm      : %s\nSorting field  : IP Address\nRecords sorted : %d\nExecution time : %.3f ms\n",
           choice == 1 ? "Merge Sort" : "Quick Sort", n, 1000.0 * (double)(end - start) / CLOCKS_PER_SEC);
    display_logs(logs, n);
}

static void print_path_recursive(const int parent[], int node, const char *names[])
{
    if (parent[node] >= 0) { print_path_recursive(parent, parent[node], names); printf(" -> "); }
    printf("%s", names[node]);
}

static void attack_graph_ui(void)
{
    const char *names[5] = {"Internet Gateway","Web Server","Authentication Server","Database Server","Critical File Server"};
    int parent[5], i, cost = dijkstra_demo(parent);
    printf("\n========== ATTACK GRAPH ANALYSIS ==========\n");
    for (i = 0; i < 5; i++) printf("Host %d : %s\n", i, names[i]);
    printf("\n--- Dijkstra Shortest Attack Path ---\nPath: "); print_path_recursive(parent, 4, names); printf("\n");
    printf("Total path cost: %d\n", cost);
    printf("Meaning: lowest-cost suspicious route by which an attacker could reach the critical server.\n");
    printf("\n--- Prim Minimum Spanning Tree ---\nMinimum monitoring network cost: %d\n", prim_demo());
    printf("Meaning: minimum-cost set of links required to keep all five hosts connected for monitoring.\n");
    printf("\nAlgorithms used: Dijkstra + Prim\n===========================================\n");
}

static void optimize_ui(void)
{
    const int value[] = {25,40,30,50}; const int cost[] = {2,4,3,5};
    printf("\n========== SECURITY RESPONSE OPTIMIZATION ==========\n");
    printf("ID  Response Action              Cost  Security Value\n----------------------------------------------------\n");
    printf("1   Block malicious IP             2       25\n2   Isolate infected host          4       40\n3   Deep malware scan              3       30\n4   Protect critical server        5       50\n");
    printf("\nAvailable response budget: 7\n\n--- 0/1 Knapsack ---\n");
    printf("Best achievable security value: %d\n", knapsack01(value, cost, 4, 7));
    printf("One optimal selection: Block malicious IP + Protect critical server (cost 7, value 75).\n");
    printf("Meaning: maximize protection without exceeding the limited response budget.\n");
    printf("\n--- Ford-Fulkerson Maximum Flow ---\nMaximum containment capacity: %d units\n", ford_fulkerson_demo());
    printf("Meaning: maximum suspicious traffic/response load that can pass through the containment network.\n");
    printf("\nAlgorithms used: 0/1 Knapsack + Ford-Fulkerson\n====================================================\n");
}

static void pattern_ui(const LogEntry logs[], int n)
{
    char pattern[64]; int i, total = 0, matches[4] = {0}; double times[4]; clock_t start, end;
    if (n <= 0) { printf("\nNo logs loaded. Choose option 1 first.\n"); return; }
    printf("\n========== MALICIOUS PATTERN / SIGNATURE SEARCH ==========\n");
    printf("Search suspicious IPs, users, events, files or malware signatures.\n");
    printf("Examples: malware, /etc/passwd, LOGIN_FAILED, root, PORT_SCAN, 45.21.18.7\nEnter suspicious pattern: ");
    if (!read_text_prompt(NULL, pattern, sizeof(pattern))) { printf("No pattern entered. Returning to menu.\n"); return; }
    for (int alg = 0; alg < 4; alg++) {
        start = clock();
        for (i = 0; i < n; i++) {
            char text[512]; snprintf(text, sizeof(text), "%s %s %s %s %s", logs[i].ip, logs[i].user, logs[i].event, logs[i].detail, logs[i].time);
            if (alg == 0) matches[alg] += naive_search(text, pattern);
            else if (alg == 1) matches[alg] += rabin_karp_search(text, pattern);
            else if (alg == 2) matches[alg] += kmp_search(text, pattern);
            else matches[alg] += finite_automaton_search(text, pattern);
        }
        end = clock(); times[alg] = 1000.0 * (double)(end - start) / CLOCKS_PER_SEC;
    }
    printf("\nPattern searched: \"%s\"\nMatch found: %s\n", pattern, matches[0] ? "YES" : "NO");
    if (matches[0]) {
        printf("\nMatching log records:\n");
        for (i = 0; i < n; i++) {
            char text[512]; snprintf(text, sizeof(text), "%s %s %s %s %s", logs[i].ip, logs[i].user, logs[i].event, logs[i].detail, logs[i].time);
            if (naive_search(text, pattern)) { printf("ID %d | %s | %s | %s | %s | %s | sev=%d\n", logs[i].id, logs[i].time, logs[i].ip, logs[i].user, logs[i].event, logs[i].detail, logs[i].severity); total++; }
        }
    }
    printf("\n%-20s %-10s %-12s\n", "Algorithm", "Matches", "Time(ms)");
    printf("------------------------------------------------\n");
    printf("Naive Search         %-10d %.6f\n", matches[0], times[0]);
    printf("Rabin-Karp           %-10d %.6f\n", matches[1], times[1]);
    printf("KMP                  %-10d %.6f\n", matches[2], times[2]);
    printf("Finite Automaton     %-10d %.6f\n", matches[3], times[3]);
    printf("\nResult: %d log record(s) contain the requested signature.\n", total);
    printf("===========================================================\n");
}


static void algorithm_explorer(void)
{
    int choice = -1;
    while (choice != 0) {
        printf("\n==============================================================\n");
        printf("             12 CORE ALGORITHMS - VIVA EXPLORER\n");
        printf("==============================================================\n");
        printf("Focused set selected from the syllabus and Unit 5/6 notice.\n");
        printf("--------------------------------------------------------------\n");
        printf("1  Merge Sort (run Main Menu option 5 -> 1)\n");
        printf("2  Binary Search (run Main Menu option 4)\n");
        printf("3  Dijkstra + Prim (core graph demo)\n");
        printf("4  DP core: 0/1 Knapsack + Floyd-Warshall\n");
        printf("5  Unit V core: Subset Sum + Knapsack B&B + TSP\n");
        printf("6  Maximum Bipartite Matching\n");
        printf("7  String core: Naive + KMP\n");
        printf("8  Run ALL core viva demonstrations\n");
        printf("0  Return to Cybersecurity Engine\n");
        if (!read_int_prompt("Explorer choice: ", &choice)) {
            printf("Invalid input. Enter a number from 0 to 8.\n");
            if (feof(stdin)) return;
            choice = -1; continue;
        }
        if (choice == 1) printf("Use Main Menu option 5, then choose 1 for Merge Sort on security logs.\n");
        else if (choice == 2) printf("Use Main Menu option 4 to demonstrate iterative and recursive Binary Search on IPs.\n");
        else if (choice == 3) attack_graph_ui();
        else if (choice == 4) cyber_dynamic_graph_analysis();
        else if (choice == 5) { cyber_response_exact_analysis(); cyber_dynamic_graph_analysis(); }
        else if (choice == 6) cyber_flow_assignment_crt();
        else if (choice == 7) string_matching_explorer_demo();
        else if (choice == 8) {
            printf("\nCORE 1-2: Merge Sort and Binary Search are demonstrated from Main Menu options 5 and 4.\n");
            attack_graph_ui();
            cyber_dynamic_graph_analysis();
            cyber_response_exact_analysis();
            cyber_flow_assignment_crt();
            string_matching_explorer_demo();
        }
        else if (choice != 0) printf("Invalid Explorer choice.\n");
    }
}

int main(int argc, char **argv)
{
    static LogEntry logs[MAX_LOGS]; static Alert alerts[MAX_ALERTS]; int choice = -1;
    const char *file = argc > 1 ? argv[1] : "data/attack_logs.csv";
    int n = load_logs(file, logs, MAX_LOGS);
    printf("\nDefault dataset: %s\n", file);
    if (n > 0) printf("Auto-loaded %d security log records. System ready.\n", n);
    else printf("Default dataset could not be loaded. Use Option 1 after checking the file path.\n");
    while (choice != 0) {
        print_menu(n, file);
        if (!read_int_prompt("Choice: ", &choice)) {
            printf("Invalid input. Enter a number from 0 to 11.\n");
            if (feof(stdin)) break;
            continue;
        }
        if (choice == 1) {
            char path[256];
            printf("Available: data/attack_logs.csv, data/normal_logs.csv, data/capacity_shock.csv, data/stress_logs.csv\n");
            if (read_text_prompt("Enter CSV path (blank keeps current): ", path, sizeof(path))) {
                int loaded = load_logs(path, logs, MAX_LOGS);
                if (loaded > 0) {
                    static char selected_file[256];
                    snprintf(selected_file, sizeof(selected_file), "%s", path);
                    file = selected_file;
                    n = loaded;
                } else printf("Keeping previous dataset selection.\n");
            }
            printf("Loaded dataset: %s (%d events)\n", file, n);
        }
        else if (choice == 2) { security_overview(logs, n); display_logs(logs, n); }
        else if (choice == 3) {
            print_threats(logs, n, alerts);
            printf("\n--- Threat Trend & Divide-and-Conquer Analytics ---\n");
            cyber_divide_conquer_analysis();
        }
        else if (choice == 4) {
            char ip[64]; LogEntry *copy; int iterative, recursive;
            if (n <= 0) { printf("\nNo logs loaded. Choose option 1 first.\n"); continue; }
            copy = malloc((size_t)n * sizeof(LogEntry)); if (copy == NULL) continue;
            memcpy(copy, logs, (size_t)n * sizeof(LogEntry)); merge_sort(copy, 0, n - 1);
            if (!read_text_prompt("Enter IP address to search: ", ip, sizeof(ip))) { free(copy); printf("No IP entered. Returning to menu.\n"); continue; }
            iterative = binary_search_ip(copy, n, ip); recursive = recursive_binary_search_ip(copy, 0, n - 1, ip);
            printf("Iterative Binary Search: %s\nRecursive Binary Search: %s\n", iterative >= 0 ? "FOUND" : "NOT FOUND", recursive >= 0 ? "FOUND" : "NOT FOUND");
            if (iterative >= 0) printf("Record: ID %d | %s | %s | %s | %s\n", copy[iterative].id, copy[iterative].time, copy[iterative].ip, copy[iterative].user, copy[iterative].event);
            free(copy);
        }
        else if (choice == 5) {
            sort_logs_ui(logs, n);
            printf("\n--- Security Event Scheduling & Log Compression Analysis ---\n");
            cyber_greedy_operations();
        }
        else if (choice == 6) {
            attack_graph_ui();
            printf("\n--- Extended Attack-Path / Investigation Analysis ---\n");
            cyber_dynamic_graph_analysis();
        }
        else if (choice == 7) {
            optimize_ui();
            printf("\n--- Exact Response, Assignment & Verification Analysis ---\n");
            cyber_response_exact_analysis();
            cyber_flow_assignment_crt();
        }
        else if (choice == 8) pattern_ui(logs, n);
        else if (choice == 9) {
            if (n > 0) run_benchmarks(logs, n);
            else printf("\nBENCHMARK NOT STARTED: load a dataset with Option 1 first.\n");
        }
        else if (choice == 10) {
            int exported;
            if (n <= 0) { printf("Load a dataset first.\n"); continue; }
            exported = export_security_report("results/incident_report.csv", logs, n);
            if (exported < 0) printf("Could not write results/incident_report.csv\n");
            else printf("Exported %d incident(s) to results/incident_report.csv\n", exported);
        }
        else if (choice == 11) algorithm_explorer();
        else if (choice != 0) printf("Invalid menu choice.\n");
    }
    return 0;
}
