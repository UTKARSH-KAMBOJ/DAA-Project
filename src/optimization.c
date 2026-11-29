#include "engine.h"
#include <limits.h>
#include <stdlib.h>

/* 0/1 Knapsack DP: O(n*budget) time, O(budget) space. */
int knapsack01(const int value[], const int cost[], int n, int budget)
{
    int *dp = calloc((size_t)(budget + 1), sizeof(int));
    int i, b, answer;
    if (dp == NULL) return 0;
    for (i = 0; i < n; i++) {
        for (b = budget; b >= cost[i]; b--) {
            int candidate = dp[b - cost[i]] + value[i];
            if (candidate > dp[b]) dp[b] = candidate;
        }
    }
    answer = dp[budget];
    free(dp);
    return answer;
}

/* Ford-Fulkerson using BFS augmenting paths (Edmonds-Karp style). */
int ford_fulkerson_demo(void)
{
    int capacity[4][4] = {{0,10,5,0},{0,0,15,10},{0,4,0,10},{0,0,0,0}};
    int flow = 0;
    while (1) {
        int parent[4] = {-1,-1,-1,-1}, queue[4], head = 0, tail = 0, u, v, bottleneck = INT_MAX;
        queue[tail++] = 0; parent[0] = 0;
        while (head < tail && parent[3] < 0) {
            u = queue[head++];
            for (v = 0; v < 4; v++) {
                if (parent[v] < 0 && capacity[u][v] > 0) { parent[v] = u; queue[tail++] = v; }
            }
        }
        if (parent[3] < 0) break;
        for (v = 3; v != 0; v = parent[v]) if (capacity[parent[v]][v] < bottleneck) bottleneck = capacity[parent[v]][v];
        for (v = 3; v != 0; v = parent[v]) { capacity[parent[v]][v] -= bottleneck; capacity[v][parent[v]] += bottleneck; }
        flow += bottleneck;
    }
    return flow;
}
