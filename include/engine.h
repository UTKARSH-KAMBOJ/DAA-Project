#ifndef ENGINE_H
#define ENGINE_H
#define MAX_LOGS 10000
#define MAX_ALERTS 1000
#define STR 160

typedef struct {
    int id;
    char time[32];
    char ip[64];
    char user[64];
    char event[64];
    char detail[STR];
    int severity;
} LogEntry;

typedef struct {
    char ip[64];
    char type[32];
    char explanation[320];
    int score;
} Alert;

int load_logs(const char *file, LogEntry logs[], int max_logs);
void display_logs(const LogEntry logs[], int n);
int detect_threats(const LogEntry logs[], int n, Alert alerts[], int max_alerts);
void merge_sort(LogEntry logs[], int left, int right);
void quick_sort(LogEntry logs[], int low, int high);
int binary_search_ip(const LogEntry logs[], int n, const char *ip);
int recursive_binary_search_ip(const LogEntry logs[], int left, int right, const char *ip);
int naive_search(const char *text, const char *pattern);
int kmp_search(const char *text, const char *pattern);
int rabin_karp_search(const char *text, const char *pattern);
int finite_automaton_search(const char *text, const char *pattern);
int knapsack01(const int value[], const int cost[], int n, int budget);
int dijkstra_demo(int parent_out[5]);
int prim_demo(void);
int ford_fulkerson_demo(void);
void run_benchmarks(const LogEntry logs[], int n);
void cyber_divide_conquer_analysis(void);
void cyber_greedy_operations(void);
void cyber_dynamic_graph_analysis(void);
void cyber_response_exact_analysis(void);
void cyber_flow_assignment_crt(void);
void string_matching_explorer_demo(void);
void security_overview(const LogEntry logs[], int n);
void simulate_containment(const LogEntry logs[], int n, const Alert alerts[], int count);
int export_security_report(const char *filename, const LogEntry logs[], int n);
#endif
