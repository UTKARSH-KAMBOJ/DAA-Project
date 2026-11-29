# Core 12 Algorithms - Project Viva Focus

This delivery keeps the full cybersecurity engine and its original syllabus implementations, but the recommended viva/presentation focus is limited to these 12 algorithms.

| # | Algorithm | Unit | Cybersecurity use in this project | Key complexity to remember |
|---|---|---|---|---|
| 1 | Merge Sort | II | Sort security logs by IP | O(n log n) |
| 2 | Binary Search | II | Search an IP in sorted logs | O(log n) |
| 3 | Dijkstra | III | Lowest-cost attack path | O(V^2) in simple matrix form; heap versions are faster |
| 4 | Prim | III | Minimum-cost monitoring network | O(V^2) in simple matrix form |
| 5 | 0/1 Knapsack (DP) | IV | Maximize security value under response budget | O(nW) |
| 6 | Floyd-Warshall | IV | All-pairs shortest attack-path costs | O(V^3) |
| 7 | Subset Sum (Backtracking) | V | Check whether an exact response/resource target can be formed | O(2^n) worst case |
| 8 | 0/1 Knapsack (Branch & Bound) | V | Exact response optimization with pruning | Exponential worst case; pruning improves practical search |
| 9 | TSP | IV/V | Minimum investigation tour / exact-route comparison | Exponential; DP form O(n^2 2^n) |
| 10 | Maximum Bipartite Matching | VI | Assign analysts/resources to alerts | Depends on implementation; DFS augmenting-path form O(VE) |
| 11 | Naive String Matching | VI | Search malware/signature patterns | O((n-m+1)m) worst case |
| 12 | KMP | VI | Efficient malware/signature search | O(n+m) |

## Unit V-VI topics to prioritize
The faculty notice especially emphasizes Subset Sum, 0/1 Knapsack, Branch-and-Bound Knapsack, TSP, Maximum Bipartite Matching, Naive String Matching, KMP, and the theory of P, NP, NP-Complete, NP-Hard and reducibility.

## One-line project explanation
The system loads cybersecurity event logs, detects and correlates suspicious activity, searches and sorts records, models attack paths, optimizes limited response resources, assigns alerts, searches malicious signatures, benchmarks algorithms and exports an incident report.

## Best demonstration order
1. Main menu 2 - Display logs.
2. Main menu 3 - Detect threats.
3. Main menu 4 - Binary Search (try 45.21.18.7).
4. Main menu 5 -> 1 - Merge Sort.
5. Main menu 6 - Dijkstra + Prim attack graph.
6. Main menu 7 - Response optimization.
7. Main menu 8 - Search `malware` (Naive/KMP are the viva focus).
8. Main menu 11 -> 8 - Core viva demonstrations.

## Complexity-class theory (not an algorithm)
- P: decision problems solvable in polynomial time by a deterministic algorithm.
- NP: decision problems whose proposed solutions can be verified in polynomial time.
- NP-Complete: problems that are both in NP and NP-hard.
- NP-Hard: at least as hard as every problem in NP; need not itself be in NP.
- Reducibility: transform one problem to another in polynomial time to relate their difficulty.
