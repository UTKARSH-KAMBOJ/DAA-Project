# Minimum Demonstration Guide

Run `sh scripts/run_demo.sh`. It creates `results/scenario_comparison.txt` using the same threat detector on all three required cases.

## 1. Normal operation
Use `data/normal_logs.csv` as the benign baseline. It checks that ordinary activity loads without inventing malicious incidents.

## 2. Capacity / constraint shock
Use `data/capacity_shock.csv`. Compare alert count/severity with normal operation, then use menu option 7 to discuss limited response budget (0/1 Knapsack) and containment capacity (Ford-Fulkerson).

## 3. Large-data stress
Use `data/stress_logs.csv` (2,000 reproducible synthetic events). Load it and run option 9 to compare Merge/Quick Sort, iterative/recursive Binary Search, and the four string matchers.

## Examiner sequence
1. `make clean && make`
2. `sh tests/run_tests.sh`
3. `sh scripts/run_demo.sh`
4. `./cyber_engine data/normal_logs.csv` -> option 3
5. `./cyber_engine data/capacity_shock.csv` -> options 3 and 7
6. `./cyber_engine data/stress_logs.csv` -> options 3 and 9
7. Option 11 demonstrates individual syllabus algorithms for viva.

Correctness is shown with known test oracles and cross-algorithm agreement. Big-O describes growth; measured runtime is empirical. Exact exponential methods are restricted to bounded instances, while polynomial/greedy methods are preferred where their correctness assumptions fit.
