#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p build results
sources=""
for source in src/*.c; do case "$source" in src/main.c) ;; *) sources="$sources $source" ;; esac; done
# shellcheck disable=SC2086
cc -std=c17 -Wall -Wextra -pedantic -Iinclude scripts/scenario_summary.c $sources -o build/scenario_summary
{
echo "CYBERSECURITY ENGINE - MINIMUM DEMONSTRATION SCENARIOS"
echo
./build/scenario_summary NORMAL data/normal_logs.csv
./build/scenario_summary CAPACITY_SHOCK data/capacity_shock.csv
./build/scenario_summary LARGE_STRESS data/stress_logs.csv
echo
echo "Compare alert counts, severity mix and measured detection time."
echo "Empirical times depend on hardware/compiler and are not fixed complexity claims."
} | tee results/scenario_comparison.txt
