# Complexity, Correctness and Production Strategy Report

## Core complexity table

| Algorithm | Time complexity | Auxiliary space | Cybersecurity mapping |
|---|---|---|---|
| Merge Sort | O(n log n) all cases | O(n) | sort logs by IP |
| Quick Sort | O(n log n) average, O(n^2) worst | O(log n) average recursion | sort logs by IP |
| Iterative Binary Search | O(log n) | O(1) | locate IP in sorted logs |
| Recursive Binary Search | O(log n) | O(log n) stack | same search, recursive form |
| Maximum Subarray | O(n log n) D&C implementation | O(log n) | strongest contiguous threat burst |
| Fast Power | O(log exponent) | O(log exponent) recursive stack | fast risk-growth calculation |
| Celebrity | O(n) candidate elimination + verification | O(1) | identify dominant communication node |
| Classical matrix multiply | O(n^3) | O(n^2) result | relationship-matrix baseline |
| Strassen | O(n^log2(7)) about O(n^2.807) | implementation dependent | matrix algorithm comparison |
| Activity Selection | O(n log n) with sorting | O(n) or O(1) after ordering | schedule response activities |
| Interval Partitioning | O(n log n) | O(n) | allocate parallel analysts/resources |
| Huffman Coding | O(n log n) | O(n) | compress event-symbol stream |
| Dijkstra (matrix) | O(V^2) | O(V) | shortest nonnegative attack path |
| Prim (matrix) | O(V^2) | O(V) | minimum monitoring network |
| Kruskal | O(E log E) | O(V) DSU | alternate MST construction |
| 0/1 Knapsack DP | O(nB) | O(nB) or O(B) | maximize protection under budget |
| Matrix Chain | O(n^3) | O(n^2) | best analytical multiplication order |
| LCS | O(nm) | O(nm) | compare event/signature sequences |
| Optimal BST | O(n^3) basic DP | O(n^2) | optimize frequent lookup structure |
| Bellman-Ford | O(VE) | O(V) | shortest paths allowing negative edges |
| Floyd-Warshall | O(V^3) | O(V^2) | all-pairs host paths |
| TSP subset DP | O(n^2 2^n) | O(n 2^n) | exact bounded inspection route |
| N-Queens | exponential backtracking | O(n) recursion/state | constraint-search demonstration |
| Sum of Subsets | O(2^n) worst | O(n) | exact subset selection demonstration |
| Ford-Fulkerson | O(E * maxflow) for integer capacities | O(V+E) | containment/network capacity |
| Bipartite Matching | O(VE) with augmenting paths | O(V) | analyst-to-incident assignment |
| CRT | polynomial in number/size of moduli | O(k) | combine modular verification values |
| Naive matching | O(nm) | O(1) | signature search |
| Rabin-Karp | O(n+m) expected, O(nm) worst | O(1) typical | rolling-hash signature search |
| KMP | O(n+m) | O(m) | deterministic signature search |
| Finite Automaton matching | O(m|Sigma|) preprocessing + O(n) scan | automaton table | repeated signature scanning |

## Recurrence solutions

**Merge Sort:** T(n)=2T(n/2)+Theta(n). By the Master Theorem, a=2, b=2 and f(n)=Theta(n), so T(n)=Theta(n log n).

**Binary Search:** T(n)=T(n/2)+Theta(1), giving Theta(log n).

**Fast Power:** T(e)=T(e/2)+Theta(1), giving Theta(log e).

**Divide-and-conquer Maximum Subarray:** T(n)=2T(n/2)+Theta(n), giving Theta(n log n).

**Strassen:** T(n)=7T(n/2)+Theta(n^2), giving Theta(n^log2(7)), approximately Theta(n^2.807).

**Quick Sort:** T(n)=T(k)+T(n-k-1)+Theta(n). Balanced partitions give Theta(n log n); consistently extreme pivots give Theta(n^2).

## Correctness evidence

The project uses small-instance oracles and invariants rather than claiming real-world intrusion-detection accuracy. Automated tests verify known record counts, benign normal-data behavior, expected attack alerts, sorting order, successful and unsuccessful binary searches, agreement of four string matchers, known Knapsack optimum 75, Prim MST cost 10 and Ford-Fulkerson max flow 15. Dijkstra also verifies a valid source parent. Integration tests exercise menu-driven threat response, matching, benchmark, export and Explorer paths.

Algorithm-specific reasoning: Merge Sort is correct because each merge combines two sorted halves while preserving order; Binary Search maintains that a possible target remains inside the current sorted interval; Knapsack DP considers include/exclude choices for each item and budget; Prim/Kruskal repeatedly add safe MST edges; Dijkstra finalizes the smallest tentative nonnegative-distance vertex; KMP never skips a possible match because its prefix table preserves the longest reusable prefix.

## Empirical benchmark interpretation

Menu option 9 measures sorting, binary-search and string-matching runtime. `scripts/run_demo.sh` measures the same threat detector on normal, capacity-shock and large-stress datasets. These timings vary by CPU, OS, compiler and load, so measured milliseconds are evidence for this run, not mathematical constants. Theoretical Big-O should be used to explain scaling.

## Complexity classes and reduction mapping

Shortest-path and MST tasks used here are polynomial-time. Decision 0/1 Knapsack and decision TSP are NP-complete; their optimization forms are NP-hard. Response selection maps directly to Knapsack: each response action is an item, resource cost is weight, security benefit is value, and available response capacity is the budget. Asking whether benefit at least K is achievable within budget B produces the decision form. The bounded exact TSP module is intentionally limited to small instances because exponential state growth is expected.

## Recommended production strategy

For large log collections, prefer O(n log n) sorting and O(log n) indexed lookup; use KMP/automaton-style matching when deterministic repeated scanning matters. Use Dijkstra only where path weights are nonnegative; use Bellman-Ford when negative weights are part of the model. Use dynamic programming when an exact bounded optimization answer is required and the state space is manageable. Restrict TSP/backtracking/branch-and-bound demonstrations to small bounded cases. In a real security product, replace classroom synthetic scoring with validated detection rules/models, streaming ingestion, durable indexes, authenticated audit logs and tested enforcement integrations. This project deliberately simulates containment and does not modify the host firewall or accounts.
