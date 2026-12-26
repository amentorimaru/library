"""Print per-case timing medians for one or more CSV files from measure.py."""
import csv
import sys
from collections import defaultdict
from pathlib import Path
from statistics import median

groups = defaultdict(list)
for path in sys.argv[1:] or [Path(__file__).with_name("results-20261226.csv")]:
    with open(path, newline="") as stream:
        for row in csv.DictReader(stream):
            op = ("mint", "inv", "log", "exp", "longlong")[int(row["op"])]
            key = (row["suite"], int(row["n"]), op, int(row["k"]), int(row["mode"]))
            groups[key].append((float(row["cold_ms"]), float(row["warm_ms"]),
                                int(row["cold_kib"]) / 1024))
print("suite          n op        k mode runs   first_ms   repeat_ms   peak_MiB")
for (suite, n, op, k, mode), samples in sorted(groups.items()):
    first, warm, peak = map(median, zip(*samples))
    print(f"{suite:8} {n:7} {op:8} {k:2} {mode:4} {len(samples):4} "
          f"{first:10.2f} {warm:11.2f} {peak:10.2f}")
