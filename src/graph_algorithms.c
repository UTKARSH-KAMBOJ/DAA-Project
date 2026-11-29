#include "engine.h"
#include <limits.h>

#define V 5

static int minimum_unvisited(const int dist[], const int visited[])
{
    int best = -1, i;
    for (i = 0; i < V; i++) {
        if (!visited[i] && (best < 0 || dist[i] < dist[best])) best = i;
    }
    return best;
}

/* Dijkstra: O(V^2) adjacency-matrix implementation for non-negative edges. */
int dijkstra_demo(int parent_out[V])
{
    const int graph[V][V] = {{0,4,2,0,0},{4,0,1,5,0},{2,1,0,8,0},{0,5,8,0,2},{0,0,0,2,0}};
    int dist[V] = {0,INT_MAX,INT_MAX,INT_MAX,INT_MAX};
    int visited[V] = {0};
    int i, v;
    for (i = 0; i < V; i++) parent_out[i] = -1;
    for (i = 0; i < V; i++) {
        int u = minimum_unvisited(dist, visited);
        if (u < 0 || dist[u] == INT_MAX) break;
        visited[u] = 1;
        for (v = 0; v < V; v++) {
            if (graph[u][v] > 0 && !visited[v] && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent_out[v] = u;
            }
        }
    }
    return dist[4];
}

/* Prim: O(V^2) adjacency-matrix MST implementation. */
int prim_demo(void)
{
    const int graph[V][V] = {{0,4,2,0,0},{4,0,1,5,0},{2,1,0,8,0},{0,5,8,0,2},{0,0,0,2,0}};
    int key[V] = {0,INT_MAX,INT_MAX,INT_MAX,INT_MAX};
    int visited[V] = {0};
    int sum = 0, i, v;
    for (i = 0; i < V; i++) {
        int u = minimum_unvisited(key, visited);
        if (u < 0) break;
        visited[u] = 1; sum += key[u];
        for (v = 0; v < V; v++) if (graph[u][v] > 0 && !visited[v] && graph[u][v] < key[v]) key[v] = graph[u][v];
    }
    return sum;
}
