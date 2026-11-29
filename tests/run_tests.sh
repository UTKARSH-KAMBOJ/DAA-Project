#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p build
sources=""
for source in src/*.c; do
    case "$source" in src/main.c) ;; *) sources="$sources $source" ;; esac
done
# shellcheck disable=SC2086
cc -std=c17 -Wall -Wextra -pedantic -Iinclude tests/test_engine.c $sources -o build/test_engine
./build/test_engine
printf '3\n8\nmalware\n9\n10\n11\n0\n0\n' | ./cyber_engine > build/integration_output.txt
grep -q 'SIMULATED INCIDENT RESPONSE' build/integration_output.txt
grep -q 'DAA ALGORITHM BENCHMARK' build/integration_output.txt
grep -q 'DAA ALGORITHM EXPLORER' build/integration_output.txt
grep -q 'Exported' build/integration_output.txt
printf 'Integration tests passed.\n'
