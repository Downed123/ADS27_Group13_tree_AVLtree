```bash
# Build command
g++ -std=c++20 -O2 -Wall -Wextra -Werror -fsanitize=address src/main.cpp src/AVLTree.cpp -o main

# Run command
./main
```

## Benchmarks

Requires Python 3 (standard library only; `matplotlib` is optional for PNG plots).

- **Linux / macOS:**
  ```bash
  python3 bench/run_bench.py
  ```

- **Windows:**
  ```bash
  python bench/run_bench.py
  ```