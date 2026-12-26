#!/bin/sh
# TEST-11 展開前後の出力比較
#   scripts/compare_bundle.sh SRC.cpp INPUT...
# SRC を元のまま（-I で include）と oj-bundle で展開した版の両方でビルドし、各入力の出力を比べる。
# 環境変数 INCLUDE（既定はこのライブラリを含む親の procon ディレクトリ）、CXX、CXXFLAGS で変更できる。
set -eu
[ $# -ge 2 ] || { echo "usage: $0 SRC.cpp INPUT..." >&2; exit 2; }
here=$(cd "$(dirname "$0")/.." && pwd)
INCLUDE=${INCLUDE:-$(cd "$here/../.." && pwd)}
CXX=${CXX:-g++}
CXXFLAGS=${CXXFLAGS:--std=c++20 -O2}
src=$1
shift
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
$CXX $CXXFLAGS -I "$INCLUDE" "$src" -o "$out/orig"
oj-bundle -I "$INCLUDE" "$src" > "$out/bundled.cpp" 2> "$out/bundle.log" || { cat "$out/bundle.log" >&2; exit 1; }
$CXX $CXXFLAGS "$out/bundled.cpp" -o "$out/bundled"
status=0
for input in "$@"; do
  "$out/orig" < "$input" > "$out/a" 2>/dev/null || echo "original exited with $? on $input" >&2
  "$out/bundled" < "$input" > "$out/b" 2>/dev/null || echo "bundled exited with $? on $input" >&2
  if cmp -s "$out/a" "$out/b"; then
    echo "same: $input"
  else
    echo "DIFF: $input"
    diff "$out/a" "$out/b" | head -20
    status=1
  fi
done
exit $status
