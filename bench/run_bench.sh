#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

BENCH_DIR="$ROOT/bench"
ENV_FILE="$BENCH_DIR/environment.txt"
CSV_FILE="$BENCH_DIR/results.csv"
PLOT_SCRIPT="$BENCH_DIR/plot.py"
BINARY="$BENCH_DIR/benchmark"

# Adjust src/AVLTree.cpp if your implementation lives elsewhere
SOURCES=(
    "$BENCH_DIR/benchmark.cpp"
    "$ROOT/src/AVLTree.cpp"
)
FLAGS=(-std=c++20 -O2 -Wall -Wextra -Werror)

if ! command -v g++ >/dev/null 2>&1; then
    echo "Error: 'g++' not found on PATH. Install GCC 12+ and try again." >&2
    exit 1
fi

for src in "${SOURCES[@]}"; do
    if [[ ! -f "$src" ]]; then
        echo "Error: missing source file: ${src#"$ROOT/"}" >&2
        echo "Edit SOURCES in bench/run_bench.sh to match your project layout." >&2
        exit 1
    fi
done

mkdir -p "$BENCH_DIR"

# 1. Log execution environment
echo "=== Logging environment ==="

DISTRO=""
if [[ -r /etc/os-release ]]; then
    DISTRO="$(awk -F= '/^PRETTY_NAME=/{gsub(/^"|"$/, "", $2); print $2}' /etc/os-release)"
fi
KERNEL="$(uname -srm)"
OS_INFO="${DISTRO:+${DISTRO} / }${KERNEL}"

CPU_MODEL="unknown"
if [[ -r /proc/cpuinfo ]]; then
    CPU_MODEL="$(awk -F':[[:space:]]*' '/^(model name|Hardware)[[:space:]]*:/ {print $2; exit}' /proc/cpuinfo)"
fi
if [[ -z "$CPU_MODEL" || "$CPU_MODEL" == "unknown" ]] && command -v lscpu >/dev/null 2>&1; then
    CPU_MODEL="$(lscpu | awk -F':[[:space:]]*' '/Model name/ {print $2; exit}')"
fi
CPU_MODEL="${CPU_MODEL:-unknown}"
CORES="$(nproc 2>/dev/null || echo "unknown")"

RAM="unknown"
if [[ -r /proc/meminfo ]]; then
    RAM="$(awk '/^MemTotal:/ {printf "%.1f GiB", $2 / (1024 * 1024)}' /proc/meminfo)"
fi

GXX_VER="$(g++ --version | awk 'NR==1 {print}')"
PY_VER="$(python3 --version 2>/dev/null || echo "not installed")"

cat <<EOF | tee "$ENV_FILE"
Date:   $(date -u '+%Y-%m-%d %H:%M:%S UTC')
OS:     $OS_INFO
CPU:    $CPU_MODEL ($CORES logical cores)
RAM:    $RAM
G++:    $GXX_VER
Flags:  ${FLAGS[*]}
Python: $PY_VER
EOF

# 2. Compile benchmark binary
echo "=== Compiling benchmark ==="
g++ "${FLAGS[@]}" "${SOURCES[@]}" -o "$BINARY"

# 3. Run benchmark (stdout -> results.csv, stderr -> terminal progress)
echo "=== Running benchmark -> bench/results.csv ==="
"$BINARY" > "$CSV_FILE"

# 4. Generate plots only if python3 and matplotlib.pyplot can be imported
if [[ -f "$PLOT_SCRIPT" ]]; then
    if command -v python3 >/dev/null 2>&1 && python3 -c "import matplotlib.pyplot" >/dev/null 2>&1; then
        echo "=== Generating plots ==="
        python3 "$PLOT_SCRIPT"
    else
        echo "=== Skipping plots (python3 or matplotlib not installed) ==="
        echo "Raw data saved to bench/results.csv."
    fi
fi

echo "Done."