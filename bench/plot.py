import csv
import math
import os
import statistics
from collections import defaultdict
import matplotlib.pyplot as plt

CSV_PATH = "bench/results.csv"
OUT_DIR = "bench/plots"
os.makedirs(OUT_DIR, exist_ok=True)

# Group rows by (workload, phase, n)
grouped = defaultdict(list)
with open(CSV_PATH, newline="") as f:
    for row in csv.DictReader(f):
        key = (row["workload"], row["phase"], int(row["n"]))
        grouped[key].append({
            "key_compares": int(row["key_compares"]),
            "rotations": int(row["rotations"]),
            "max_depth": int(row["max_depth"]),
            "node_allocs": int(row["node_allocs"]),
            "elapsed_us": float(row["elapsed_us"]),
            "batch_us": float(row["batch_us"]),
        })

def median_series(workload, phase, metric, per_op=False):
    xs = sorted(n for (w, p, n) in grouped if w == workload and p == phase)
    ys = []
    for n in xs:
        vals = [r[metric] for r in grouped[(workload, phase, n)]]
        med = statistics.median(vals)
        ys.append(med / n if per_op else med)
    return xs, ys

workloads = ["sorted", "reverse", "random", "zigzag"]
WORKLOAD_STYLES = {
    "sorted":  dict(color="tab:blue",   linestyle="-",  marker="o", markersize=8, fillstyle="none", markeredgewidth=1.6, zorder=4),
    "reverse": dict(color="tab:orange", linestyle="--", marker="x", markersize=6, markeredgewidth=1.6, zorder=5),
    "random":  dict(color="tab:green",  linestyle="-",  marker="s", markersize=5, zorder=3),
    "zigzag":  dict(color="tab:red",    linestyle="-.", marker="^", markersize=5, zorder=2),
}

# 1. Tree Height (max_depth) vs. Theoretical AVL Bounds
plt.figure(figsize=(8, 5))
all_ns = sorted({n for (_, _, n) in grouped})
for w in workloads:
    xs, ys = median_series(w, "insert", "max_depth")
    plt.plot(xs, ys, label=w, **WORKLOAD_STYLES[w])

lower = [math.floor(math.log2(n)) for n in all_ns]
upper = [1.4404 * math.log2(n + 2) - 0.328 for n in all_ns]
plt.plot(all_ns, lower, "--", color="gray", label="Lower bound: floor(log2 N)")
plt.plot(all_ns, upper, "--", color="black", label="AVL bound: 1.44 log2(N+2) - 0.328")
plt.xscale("log", base=2)
plt.xlabel("N (number of keys, log2 scale)")
plt.ylabel("Max Depth Reached")
plt.title("AVL Tree Max Depth vs. Theoretical Bounds")
plt.grid(True, which="both", alpha=0.3)
plt.legend()
plt.tight_layout()
plt.savefig(f"{OUT_DIR}/height_vs_bounds.png", dpi=150)
plt.close()

# 2. Key Comparisons per Operation (Insert vs. Find Hit/Miss)
fig, axes = plt.subplots(1, 2, figsize=(12, 5))
for w in workloads:
    xs, ys = median_series(w, "insert", "key_compares", per_op=True)
    axes[0].plot(xs, ys, label=w, **WORKLOAD_STYLES[w])
axes[0].set_xscale("log", base=2)
axes[0].set_xlabel("N (log2 scale)")
axes[0].set_ylabel("Key Compares / N")
axes[0].set_title("Insert: Comparisons per Operation")
axes[0].grid(True, which="both", alpha=0.3)
axes[0].legend()

for w in ["sorted", "random"]:
    for phase, style in [("find_hit", "-o"), ("find_miss", "--s")]:
        xs, ys = median_series(w, phase, "key_compares", per_op=True)
        axes[1].plot(xs, ys, style, label=f"{w} ({phase})")
axes[1].set_xscale("log", base=2)
axes[1].set_xlabel("N (log2 scale)")
axes[1].set_ylabel("Key Compares / N")
axes[1].set_title("Find: Hit vs. Miss Comparisons per Operation")
axes[1].grid(True, which="both", alpha=0.3)
axes[1].legend()

plt.tight_layout()
plt.savefig(f"{OUT_DIR}/compares_per_op.png", dpi=150)
plt.close()

# 3. Wall-Clock Time per Operation (batch_us / N)
fig, axes = plt.subplots(1, 2, figsize=(12, 5))
for w in workloads:
    xs, ys = median_series(w, "insert", "batch_us", per_op=True)
    axes[0].plot(xs, ys, label=w, **WORKLOAD_STYLES[w])
axes[0].set_xscale("log", base=2)
axes[0].set_xlabel("N (log2 scale)")
axes[0].set_ylabel("Median Time / N (us)")
axes[0].set_title("Insert: Wall-Clock Time per Operation")
axes[0].grid(True, which="both", alpha=0.3)
axes[0].legend()

for w in ["sorted", "random"]:
    for phase, style in [("find_hit", "-o"), ("find_miss", "--s")]:
        xs, ys = median_series(w, phase, "batch_us", per_op=True)
        axes[1].plot(xs, ys, style, label=f"{w} ({phase})")
axes[1].set_xscale("log", base=2)
axes[1].set_xlabel("N (log2 scale)")
axes[1].set_ylabel("Median Time / N (us)")
axes[1].set_title("Find: Wall-Clock Time per Operation")
axes[1].grid(True, which="both", alpha=0.3)
axes[1].legend()

plt.tight_layout()
plt.savefig(f"{OUT_DIR}/time_per_op.png", dpi=150)
plt.close()

# 4. Rotations per Insert
plt.figure(figsize=(8, 5))
for w in workloads:
    xs, ys = median_series(w, "insert", "rotations", per_op=True)
    plt.plot(xs, ys, label=w, **WORKLOAD_STYLES[w])
plt.xscale("log", base=2)
plt.xlabel("N (log2 scale)")
plt.ylabel("Primitive Rotations / N")
plt.title("Rebalancing Cost: Rotations per Insert")
plt.grid(True, which="both", alpha=0.3)
plt.legend()
plt.tight_layout()
plt.savefig(f"{OUT_DIR}/rotations_per_insert.png", dpi=150)
plt.close()

# Print Markdown summary table at the largest N for REPORT.md
max_n = max(all_ns)
print(f"\n### Median Results at N = {max_n}\n")
print("| Workload | Phase | Compares / op | Rotations / op | Max Depth | Time / op (us) |")
print("| :--- | :--- | ---: | ---: | ---: | ---: |")
for w in workloads:
    for phase in ["insert", "find_hit", "find_miss"]:
        rows = grouped[(w, phase, max_n)]
        cmp_op = statistics.median(r["key_compares"] for r in rows) / max_n
        rot_op = statistics.median(r["rotations"] for r in rows) / max_n
        depth = int(statistics.median(r["max_depth"] for r in rows))
        time_op = statistics.median(r["batch_us"] for r in rows) / max_n
        print(f"| {w} | {phase} | {cmp_op:.2f} | {rot_op:.3f} | {depth} | {time_op:.3f} |")

print(f"\nSaved plots to {OUT_DIR}/")