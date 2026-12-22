## Platform Support

This project was developed and tested on **Linux** (GCC with C++20).

Windows is **not** officially supported.

## Build & Run

```bash
# Build command
g++ -std=c++20 -O2 -Wall -Wextra -Werror -fsanitize=address src/main.cpp src/AVLTree.cpp -o main

# Run command
./main
```

## Benchmarks

Requires `g++` (GCC 12+ with C++20 support). Python 3 with `matplotlib`
is optional and only needed to generate PNG plots.

Logs the environment, compiles, runs the benchmark, and generates plots if
`python3` and `matplotlib` are available:

```bash
./bench/run_bench.sh
```

### Outputs

- `bench/environment.txt` — OS, CPU, RAM, compiler version, and flags used for the run (created by `bench/run_bench.sh`).
- `bench/results.csv` — raw metrics and timings for all workloads and sizes.
- `bench/plots/` — generated PNG charts (only created if `python3` and `matplotlib` are installed):
  - `height_vs_bounds.png`
  - `compares_per_op.png`
  - `time_per_op.png`
  - `rotations_per_insert.png`

# Effort division
**Kevin Vargas**: algorithm implementation on c++

**Samuele Bonecher, Gabriel Poenariu**: REPORT.md