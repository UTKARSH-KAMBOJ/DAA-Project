# Design guide

## Domain model
`LogEntry` is a CSV security event. `Alert` groups events by source IP and records a deterministic score, severity and evidence. All attacks and containment are simulated.

## Main use cases
1. Normal operations: `data/normal_logs.csv`.
2. Concurrent incidents and resource pressure: `data/capacity_shock.csv`.
3. Large stress dataset: `data/stress_logs.csv` (2,000 generated reproducible records).
4. Mixed 30-event demonstration: `data/attack_logs.csv`.

## DAA modules
Sorting/searching: `sorting.c`, `searching.c`.
Pattern detection: `string_matching.c`.
Graph analysis: `graph_algorithms.c`, `dynamic_programming.c`, `greedy.c`.
Optimization: `optimization.c`, `backtracking_bnb.c`, `flow_matching_crt.c`.
Divide and conquer: `divide_conquer.c`.
Performance: `benchmark.c`.

## Safety and limits
No real firewall blocks, account locking, malware removal or device protection occurs. Severity scores are educational rules and not verified threat intelligence. Graph modules include mapped classroom examples and should not be presented as production network telemetry.
