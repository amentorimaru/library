"""Print an inclusive range from a committed header with a GitHub permalink."""
import argparse
from pathlib import Path
import subprocess
from urllib.parse import quote

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("header", help="path relative to cpp/include")
parser.add_argument("first", type=int)
parser.add_argument("last", type=int)
parser.add_argument("--ref", default="HEAD")
args = parser.parse_args()
header = Path(args.header)
if header.is_absolute() or ".." in header.parts or header.suffix != ".hpp":
    parser.error("expected a relative .hpp path")
path = (Path("cpp/include") / header).as_posix()


def git(*argv):
    return subprocess.check_output(["git", *argv], cwd=root, text=True)


try:
    rev = git("rev-parse", "--verify", "--end-of-options", args.ref + "^{commit}").strip()
    source = git("show", f"{rev}:{path}")
except subprocess.CalledProcessError:
    parser.error("check the revision and committed header path")
lines = source.splitlines()
if not 1 <= args.first <= args.last <= len(lines):
    parser.error(f"expected 1 <= first <= last <= {len(lines)}")
fragment = lines[args.first - 1:args.last]
if fragment[-1].rstrip().endswith("\\"):
    parser.error("range ends inside a line continuation")
print(f"// BEGIN https://github.com/amentorimaru/library/blob/{rev}/{quote(path)}#L{args.first}-L{args.last}")
print(*fragment, sep="\n")
print("// END amentorimaru/library")
