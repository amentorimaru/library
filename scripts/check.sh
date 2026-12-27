#!/bin/sh
# ローカル検証：単独 include、二重 include・複数翻訳単位、単体テスト（サニタイザ付き）
# test/unit/NAME.cpp を実行する。NAME.py があれば python3 NAME.py <実行ファイル> で差分検証する。
set -eu
cd "$(dirname "$0")/.."
CXX=${CXX:-g++}
STD=${STD:--std=c++20}
FLAGS="$STD -Wall -Wextra -Wconversion -Wshadow -Werror -O2 -fsanitize=address,undefined -fno-sanitize-recover=all"
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT

# API リファレンス（reference/）がヘッダの宣言と一致しているか
python3 scripts/gen_reference.py --check
echo "reference: up to date"

headers=$(find cpp/include -name '*.hpp' | sort)
: > "$out/all.cpp"
for h in $headers; do
  printf '#include "%s"\nint main() {}\n' "$PWD/$h" > "$out/single.cpp"
  $CXX $FLAGS -fsyntax-only "$out/single.cpp"
  # 普段のテンプレートの all マクロ（#define all(i) begin(i),end(i)）を include の前後どちらに置いても通ること
  printf '#include <algorithm>\n#include <vector>\nusing namespace std;\n#define all(i) begin(i),end(i)\n#include "%s"\nint main() { vector<int> v{2, 1}; sort(all(v)); }\n' "$PWD/$h" > "$out/macro_before.cpp"
  $CXX $FLAGS -fsyntax-only "$out/macro_before.cpp"
  printf '#include "%s"\n#include <algorithm>\n#include <vector>\nusing namespace std;\n#define all(i) begin(i),end(i)\nint main() { vector<int> v{2, 1}; sort(all(v)); }\n' "$PWD/$h" > "$out/macro_after.cpp"
  $CXX $FLAGS -fsyntax-only "$out/macro_after.cpp"
  printf '#include "%s"\n#include "%s"\n' "$PWD/$h" "$PWD/$h" >> "$out/all.cpp"
done
echo "single include (all マクロの前後も): $(echo "$headers" | wc -l) headers"
# 全ヘッダを二重 include した 2 翻訳単位をリンクして重複定義が無いことを確かめる
cp "$out/all.cpp" "$out/tu_b.cpp"
printf 'int main() {}\n' >> "$out/all.cpp"
$CXX $FLAGS "$out/all.cpp" "$out/tu_b.cpp" -o "$out/tu"
"$out/tu"
echo "double include / two TUs: ok"
# 単一法 NTT だけを include した展開に 3 素数 CRT と実数 FFT が入らないこと（前処理後にコメントは残らない）
printf '#include "%s"\nint main() {}\n' "$PWD/cpp/include/math/ntt.hpp" > "$out/ntt_only.cpp"
if $CXX $STD -E -P "$out/ntt_only.cpp" | grep -E 'crt3|Garner|convolution_ll|std::complex|fft\(' > /dev/null; then
  echo "ntt.hpp の展開に CRT か FFT が含まれる" >&2
  exit 1
fi
echo "ntt.hpp only: no crt3 / fft"

only=${1:-}
for src in test/unit/*.cpp; do
  t=$(basename "$src" .cpp)
  if [ -n "$only" ] && [ "$t" != "$only" ]; then continue; fi
  $CXX $FLAGS "$src" -o "$out/$t"
  if [ -f "test/unit/$t.py" ]; then
    python3 "test/unit/$t.py" "$out/$t"
  else
    "$out/$t"
  fi
done
if [ -z "$only" ]; then
  $CXX $FLAGS -DLOCAL_TEST test/unit/random.cpp -o "$out/random_fixed"
  "$out/random_fixed"
  for src in test/*/*.test.cpp; do $CXX $FLAGS -fsyntax-only "$src"; done
fi
echo "all ok"
