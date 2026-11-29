#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
gcc -std=c17 -Wall -Wextra -pedantic -Iinclude src/*.c -o cyber_engine
printf '3\n5\n1\n6\n7\n8\nfail\n9\n0\n' | ./cyber_engine > tests/smoke_output.txt
grep -q 'DIVIDE & CONQUER MODULES' tests/smoke_output.txt
grep -q 'GREEDY MODULES' tests/smoke_output.txt
grep -q 'DYNAMIC PROGRAMMING MODULES' tests/smoke_output.txt
grep -q 'BACKTRACKING / BRANCH & BOUND' tests/smoke_output.txt
grep -q 'FLOW, MATCHING & NUMBER THEORY' tests/smoke_output.txt
grep -q 'Finite Automaton' tests/smoke_output.txt
grep -q 'DAA ALGORITHM BENCHMARK' tests/smoke_output.txt
echo 'Smoke test passed.'
