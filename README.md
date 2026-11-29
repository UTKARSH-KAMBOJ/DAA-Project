# Cybersecurity Log Threat Detection Engine - C17 DAA PBL

A portable educational C17 command-line cybersecurity operations system combining event logs, explainable threat correlation and the mandatory Design & Analysis of Algorithms syllabus implementations. Blocking, account locking, quarantine and traffic denial are **simulated**; the program does not modify the host firewall or accounts.

## Quick start

```sh
make
./cyber_engine
```

Equivalent GCC command: `gcc -std=c17 -Wall -Wextra -pedantic -Iinclude src/*.c -o cyber_engine`.
Windows users can use MSYS2 UCRT64 GCC and run `cyber_engine.exe`. Run commands from the project root so `data/` paths resolve.

## Main demonstration

The CLI provides loading/displaying logs, threat detection, iterative/recursive IP search, Merge/Quick sorting, graph analysis, response optimization, four string matchers, empirical benchmarks, CSV report export and an individual DAA Algorithm Explorer.

Required datasets are included: `normal_logs.csv`, `attack_logs.csv`, `capacity_shock.csv`, and `stress_logs.csv` (2,000 reproducible synthetic events). CSV fields are `id,time,ip,user,event,detail,severity`.

For the three required demonstration scenarios run:

```sh
make demo
```

This creates `results/scenario_comparison.txt`. See `docs/Demonstration_Guide.md`.

## Verification

```sh
make verify
```

This performs a clean build, expanded unit/edge/integration tests, and the three-scenario demonstration. Tests cover datasets, benign baseline behavior, invalid file, record-limit boundary, Merge/Quick Sort, iterative/recursive Binary Search, four string matchers, Knapsack, Dijkstra, Prim, Ford-Fulkerson and menu integration.

## Documentation

- `docs/User_Guide.md` - build and use
- `docs/Design_Guide.md` - architecture and algorithm mapping
- `docs/Complexity_Report.md` - recurrences, Big-O, correctness, reductions, empirical interpretation and production strategy
- `docs/Demonstration_Guide.md` - normal/capacity-shock/stress demonstration
- `docs/Viva_Guide.md` - viva preparation
- `docs/Submission_Checklist.md` - requirement checklist

## Build systems

Both `Makefile` and `CMakeLists.txt` are included. The final package is initialized as a Git repository and tagged `v1.0.0`.

## Limitations

Some syllabus algorithms are mapped to classroom cybersecurity subproblems rather than live telemetry (for example N-Queens, Strassen and CRT). Threat scoring is rule-based and synthetic, not a validated intrusion-detection model. Exact exponential algorithms are intentionally demonstrated on bounded inputs.

## Viva-focused delivery note
For a manageable explanation, use `docs/CORE_12_VIVA_GUIDE.md`. The recommended presentation focuses on 12 core algorithms selected from the syllabus and the Unit V/VI faculty notice. The complete underlying engine remains available, but the Algorithm Explorer is simplified around this core set. On Windows with older GCC, see `RUN_WINDOWS_GCC.txt`.
