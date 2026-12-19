#!/usr/bin/env python3
"""Cross-platform benchmark runner (Windows, Linux, macOS).

Uses only the Python 3 standard library to:
  1. Log the execution environment to bench/environment.txt
  2. Compile bench/benchmark.cpp with -std=c++20 -O2 -Wall -Wextra -Werror
  3. Run the benchmark binary and save CSV output to bench/results.csv
  4. Run bench/plot.py automatically if matplotlib.pyplot can be imported
"""

from datetime import datetime, timezone
import os
from pathlib import Path
import platform
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
BENCH_DIR = ROOT / "bench"
ENV_FILE = BENCH_DIR / "environment.txt"
CSV_FILE = BENCH_DIR / "results.csv"
PLOT_SCRIPT = BENCH_DIR / "plot.py"
BINARY = BENCH_DIR / ("benchmark.exe" if sys.platform == "win32" else "benchmark")

# Adjust src/AVLTree.cpp if your implementation lives elsewhere
SOURCES = [
    BENCH_DIR / "benchmark.cpp",
    ROOT / "src" / "AVLTree.cpp",
]
FLAGS = ["-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror"]


def run_capture(cmd: list[str]) -> str:
    try:
        res = subprocess.run(cmd, capture_output=True, text=True, check=True)
        return res.stdout.strip()
    except (OSError, subprocess.SubprocessError):
        return ""


def get_cpu_name() -> str:
    system = platform.system()

    if system == "Linux":
        cpuinfo = Path("/proc/cpuinfo")
        if cpuinfo.is_file():
            for line in cpuinfo.read_text(encoding="utf-8", errors="ignore").splitlines():
                if line.lower().startswith(("model name", "hardware")):
                    parts = line.split(":", 1)
                    if len(parts) == 2 and parts[1].strip():
                        return parts[1].strip()
        for line in run_capture(["lscpu"]).splitlines():
            if "Model name" in line:
                parts = line.split(":", 1)
                if len(parts) == 2 and parts[1].strip():
                    return parts[1].strip()

    elif system == "Darwin":
        out = run_capture(["sysctl", "-n", "machdep.cpu.brand_string"])
        if out:
            return out

    elif sys.platform == "win32":
        try:
            import winreg

            key_path = r"HARDWARE\DESCRIPTION\System\CentralProcessor\0"
            with winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE, key_path) as key:
                value, _ = winreg.QueryValueEx(key, "ProcessorNameString")
                if value and str(value).strip():
                    return str(value).strip()
        except OSError:
            pass

    return platform.processor() or "unknown"


def get_ram_gib() -> str:
    system = platform.system()

    if system == "Linux":
        meminfo = Path("/proc/meminfo")
        if meminfo.is_file():
            for line in meminfo.read_text(encoding="utf-8", errors="ignore").splitlines():
                if line.startswith("MemTotal:"):
                    fields = line.split()
                    if len(fields) >= 2 and fields[1].isdigit():
                        return f"{int(fields[1]) / (1024 ** 2):.1f} GiB"

    elif system == "Darwin":
        out = run_capture(["sysctl", "-n", "hw.memsize"])
        if out.isdigit():
            return f"{int(out) / (1024 ** 3):.1f} GiB"

    elif sys.platform == "win32":
        try:
            import ctypes

            class MEMORYSTATUSEX(ctypes.Structure):
                _fields_ = [
                    ("dwLength", ctypes.c_uint32),
                    ("dwMemoryLoad", ctypes.c_uint32),
                    ("ullTotalPhys", ctypes.c_uint64),
                    ("ullAvailPhys", ctypes.c_uint64),
                    ("ullTotalPageFile", ctypes.c_uint64),
                    ("ullAvailPageFile", ctypes.c_uint64),
                    ("ullTotalVirtual", ctypes.c_uint64),
                    ("ullAvailVirtual", ctypes.c_uint64),
                    ("ullAvailExtendedVirtual", ctypes.c_uint64),
                ]

            stat = MEMORYSTATUSEX()
            stat.dwLength = ctypes.sizeof(MEMORYSTATUSEX)
            if ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(stat)):
                return f"{stat.ullTotalPhys / (1024 ** 3):.1f} GiB"
        except (OSError, AttributeError):
            pass

    return "unknown"


def has_matplotlib() -> bool:
    try:
        res = subprocess.run(
            [sys.executable, "-c", "import matplotlib.pyplot"],
            stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL,
            cwd=ROOT,
        )
        return res.returncode == 0
    except OSError:
        return False


def main() -> int:
    gxx = shutil.which("g++")
    if gxx is None:
        print("Error: 'g++' not found on PATH. Install GCC 12+ and try again.", file=sys.stderr)
        return 1

    missing = [str(p.relative_to(ROOT)) for p in SOURCES if not p.is_file()]
    if missing:
        print(f"Error: missing source file(s): {', '.join(missing)}", file=sys.stderr)
        print("Edit SOURCES in bench/run_bench.py to match your project layout.", file=sys.stderr)
        return 1

    BENCH_DIR.mkdir(parents=True, exist_ok=True)

    # 1. Log execution environment
    print("=== Logging environment ===")
    gxx_version = run_capture([gxx, "--version"]).splitlines()
    cores = os.cpu_count()
    env_text = "\n".join([
        f"Date:   {datetime.now(timezone.utc).strftime('%Y-%m-%d %H:%M:%S UTC')}",
        f"OS:     {platform.system()} {platform.release()} ({platform.machine()})",
        f"CPU:    {get_cpu_name()} ({cores if cores else 'unknown'} logical cores)",
        f"RAM:    {get_ram_gib()}",
        f"G++:    {gxx_version[0] if gxx_version else 'unknown'}",
        f"Flags:  {' '.join(FLAGS)}",
        f"Python: {platform.python_version()}",
        "",
    ])
    ENV_FILE.write_text(env_text, encoding="utf-8")
    print(env_text, end="")

    # 2. Compile benchmark binary
    print("=== Compiling benchmark ===")
    compile_cmd = [gxx, *FLAGS, *(str(p) for p in SOURCES), "-o", str(BINARY)]
    res = subprocess.run(compile_cmd, cwd=ROOT)
    if res.returncode != 0:
        return res.returncode

    # 3. Run benchmark (stdout -> results.csv, stderr -> terminal progress)
    print(f"=== Running benchmark -> {CSV_FILE.relative_to(ROOT)} ===")
    with CSV_FILE.open("wb") as out_file:
        res = subprocess.run([str(BINARY)], cwd=ROOT, stdout=out_file)
    if res.returncode != 0:
        return res.returncode

    # 4. Generate plots only if matplotlib.pyplot can actually be imported
    if PLOT_SCRIPT.is_file() and has_matplotlib():
        print("=== Generating plots ===")
        res = subprocess.run([sys.executable, str(PLOT_SCRIPT)], cwd=ROOT)
        if res.returncode != 0:
            return res.returncode
    elif PLOT_SCRIPT.is_file():
        print("=== Skipping plots (matplotlib not installed) ===")
        print(f"Raw data saved to {CSV_FILE.relative_to(ROOT)}.")

    print("Done.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())