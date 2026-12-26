"""bigint.cpp の出力を Python の整数と照合する。"""
import random
import subprocess
import sys

sys.set_int_max_str_digits(0)
rng = random.Random(20261226)


def num():
    kind = rng.randrange(8)
    if kind == 0:
        x = rng.choice([0, 1, 2, 10**9 - 1, 10**9, 10**9 + 1, 10**18 - 1, 10**18, 2**63 - 1, 2**63, 2**64])
    elif kind == 1:
        x = 10 ** rng.randrange(1, 60) - rng.randrange(3)  # 繰上り・繰下りが連続する
    elif kind == 2:
        x = rng.randrange(10 ** rng.randrange(1, 30))
    elif kind == 3:
        x = rng.randrange(10 ** rng.randrange(400, 1500))  # Karatsuba
    else:
        x = rng.randrange(10 ** rng.randrange(1, 200))
    return -x if rng.randrange(2) else x


def fmt(x):
    s = str(x)
    r = rng.randrange(6)
    if r == 0:  # 先頭ゼロ・正符号
        s = ("-" if x < 0 else rng.choice(["", "+"])) + "0" * rng.randrange(1, 5) + str(abs(x))
    elif r == 1 and x == 0:
        s = "-0"
    return s


def tdiv(a, b):
    q = abs(a) // abs(b)
    return -q if (a < 0) != (b < 0) else q


lines, expect = [], []
for _ in range(30000):
    a, b = num(), num()
    op = rng.choice(["+", "-", "*", "/", "%", "cmp", "neg", "rt"])
    if op in "/%" and b == 0:
        b = 7
    if op in "/%" and rng.randrange(3) == 0 and b != 0:
        a = b * num() + rng.randrange(-abs(b) + 1, abs(b))  # 商・余りの境界
    lines.append(f"{op} {fmt(a)} {fmt(b)}")
    if op == "+": e = a + b
    elif op == "-": e = a - b
    elif op == "*": e = a * b
    elif op == "/": e = tdiv(a, b)
    elif op == "%": e = a - tdiv(a, b) * b
    elif op == "cmp":
        c = (a > b) - (a < b)
        e = f"{c} {int(a == b)}{int(a < b)}{int(a <= b)}{int(a > b)}{int(a >= b)}{int(a != b)}"
    elif op == "neg": e = -a
    else: e = a
    expect.append(str(e))

out = subprocess.run([sys.argv[1]], input="\n".join(lines) + "\n", capture_output=True, text=True, check=True).stdout.split("\n")
for i, (l, e) in enumerate(zip(lines, expect)):
    if out[i] != e:
        sys.exit(f"mismatch: {l[:200]}\n got {out[i][:200]}\n exp {e[:200]}")
assert len(out) >= len(expect)
print("bigint: ok")
