# User guide

Build on Ubuntu/Linux from the project root:

```sh
gcc -std=c17 -Wall -Wextra -pedantic -Iinclude src/*.c -o cyber_engine
./cyber_engine
```

On Windows with MSYS2 UCRT64 GCC, compile from the root and run `cyber_engine.exe`.

The default dataset `data/attack_logs.csv` auto-loads. Option 1 switches to a different CSV file. Option 3 prints correlated incidents and simulated defensive actions. Option 10 writes a CSV report under `results/`. All input is handled from the main menu; 0 exits.
