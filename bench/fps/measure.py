"""Linux local differential tests and timing. Never downloads headers or judge data."""
import argparse
import csv
import os
import random
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
LIB = HERE.parents[1]
SUITES = {
    # modes, input lengths, operations (10 * number of nonzeros + operation for sparse)
    "dense": ([0, 1, 2, 3, 4, 5], [1000000, 500000, 65536], [4, 0, 1, 2, 3]),
    "conv": ([0, 1, 4], [524288], [4, 0]),
    "sparse": ([4, 6], [1000000], [101, 102, 103, 11, 12, 13]),
    "portable": ([0, 1, 2, 3, 7], [1000000], [4, 0, 1, 2, 3]),
}
FIELDS = "suite n iteration op k mode cold_ms cold_kib warm_ms warm_kib".split()


def build(args, work, mode, avx):
    exe = work / f"v{mode}"
    flags = ["-O2", "-DNDEBUG"]
    if args.suite == "check":
        flags = ["-O1", "-DSELFTEST", "-fsanitize=address,undefined",
                 "-fno-sanitize-recover=all", "-no-pie"]
    if avx:
        flags.append("-mavx2")
    subprocess.run([os.getenv("CXX", "g++"), f"-std={args.std}", *flags, f"-DMODE={mode}",
                    "-I", args.acl, "-I", LIB / "cpp/include", HERE / "perf.cpp", "-o", exe],
                   check=True)
    return exe


def measure(args, work, binaries, sizes, ops):
    rng = random.Random(123)
    writer = csv.writer(sys.stdout, lineterminator="\n")
    writer.writerow(FIELDS)
    modes = list(binaries)
    for n in sizes:
        for it in range(args.runs):
            for code in ops:
                ref = work / f"expected.{code}"
                for mode in (modes if it == 0 else rng.sample(modes, len(modes))):
                    cmd = [binaries[mode], str(code), str(n), ref, "2"]
                    if it == 0 and mode == modes[0]:
                        cmd.append("save")
                    data = subprocess.check_output(cmd, text=True).split()
                    writer.writerow([args.suite, n, it, code % 10, code // 10, mode, *data])
                    sys.stdout.flush()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("suite", choices=["check", *SUITES])
    parser.add_argument("--acl", default=os.getenv("ACL_ROOT", LIB.parents[1]), type=Path,
                        help="directory containing atcoder/convolution")
    parser.add_argument("--std", default="c++20", choices=["c++17", "c++20"])
    parser.add_argument("--runs", type=int, default=5)
    parser.add_argument("--cpu", type=int, help="Linux logical CPU for timings")
    args = parser.parse_args()
    if not (args.acl / "atcoder/convolution").is_file():
        parser.error("Set --acl to the local directory containing atcoder/convolution")
    if args.runs < 1:
        parser.error("--runs must be positive")
    avx = "avx2" in Path("/proc/cpuinfo").read_text().split()
    if not avx and args.suite not in ("check", "portable"):
        parser.error("AVX2 unavailable. Use portable or check")
    with tempfile.TemporaryDirectory(prefix="fps-review-") as tmp:
        work = Path(tmp)
        if args.suite == "check":
            for mode in range(8):
                if mode in (4, 5) and not avx:
                    print(f"mode {mode} skipped (requires AVX2)")
                    continue
                exe = build(args, work, mode, mode in (4, 5))
                subprocess.run([exe], check=True, env={**os.environ, "ASAN_OPTIONS": "detect_leaks=0"})
            return
        modes, sizes, ops = SUITES[args.suite]
        binaries = {m: build(args, work, m, args.suite != "portable") for m in modes}
        if args.cpu is not None:
            os.sched_setaffinity(0, {args.cpu})
        measure(args, work, binaries, sizes, ops)


if __name__ == "__main__":
    main()
