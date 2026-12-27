# ビット演算（`bit/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## bit/bitops.hpp

BIT-13 ビット操作の関数（マクロの括弧忘れや 1 << i の int あふれを避ける）

```cpp
#include "bit/bitops.hpp"
```

- `template <typename T> bool test_bit(T x, int i)`<br>x の i ビット目が立っているか。O(1)
- `template <typename T = long long> T one_bit(int i)`<br>i ビット目だけが立った T の値を返す。O(1)
- `template <typename T> T set_bit(T x, int i)`<br>x の i ビット目を立てた値を返す。O(1)
- `template <typename T> T reset_bit(T x, int i)`<br>x の i ビット目を下ろした値を返す。O(1)
- `template <typename T> T flip_bit(T x, int i)`<br>x の i ビット目を反転した値を返す。O(1)
- `template <typename T> T put_bit(T x, int i, bool v)`<br>x の i ビット目を v にした値を返す。O(1)
- `template <typename T = long long> T low_mask(int n)`<br>下位 n ビットがすべて立った値を返す（0 ≤ n ≤ 幅）。O(1)
- `template <typename T> T get_bits(T x, int l, int r)`<br>x の [l, r) ビットを取り出して下に詰めた値を返す。O(1)
- `template <typename T, typename V> T set_bits(T x, int l, int r, V v)`<br>x の [l, r) ビットを v の下位 r − l ビットで置き換えた値を返す。O(1)
- `template <typename T> int bit_count(T x)`<br>立っているビットの数を返す。O(1)
- `template <typename T> int parity(T x)`<br>立っているビットの数の偶奇（0 か 1）を返す。O(1)
- `template <typename T> int lowest_bit(T x)`<br>最下位の立っているビットの位置を返す（0 なら −1）。O(1)
- `template <typename T> int highest_bit(T x)`<br>最上位の立っているビットの位置を返す（0 なら −1）。O(1)
- `template <typename T> T lowest_bit_value(T x)`<br>最下位の立っているビットだけを残した値（x & −x）を返す。O(1)
- `template <typename T> int bit_length(T x)`<br>2 進の桁数（最上位の位置 + 1、0 なら 0）を返す。O(1)
- `template <typename T> bool is_pow2(T x)`<br>x が 2 の冪（1, 2, 4, …）か。負数は false。O(1)
- `template <typename T> int floor_log2(T x)`<br>⌊log2 x⌋ を返す（x ≥ 1）。O(1)
- `template <typename T> int ceil_log2(T x)`<br>⌈log2 x⌉ を返す（x ≥ 1）。O(1)
- `template <typename T> T floor_pow2(T x)`<br>x 以下の最大の 2 冪を返す（x ≤ 0 なら 0）。O(1)
- `template <typename T> T ceil_pow2(T x)`<br>x 以上の最小の 2 冪を返す（x ≤ 1 なら 1。結果が型に収まること）。O(1)
- `template <typename A, typename B> bool is_subset(A a, B b)`<br>a ⊆ b（a の立っているビットがすべて b にも立っている）か。O(1)
- `template <typename T> T next_combination(T x)`<br>立っているビットの数が同じで x より大きい最小の値を返す（Gosper。x > 0、結果が型に収まること）。O(1)
- `template <typename T> T reverse_bits(T x, int n)`<br>x の下位 n ビットの並びを反転した値を返す（上位ビットは 0）。O(n)
- `template <typename T> std::vector<int> bit_positions(T x)`<br>立っているビットの位置を昇順に返す。O(popcount)
- `template <typename T> std::string to_binary(T x, int n = bitops_detail::width_v<T>)`<br>下位 n ビットを上位が左の 0/1 文字列にする（n を省略すると型の幅）。O(n)

## bit/enumerate.hpp

BIT-01〜12 ビットと列挙

```cpp
#include "bit/enumerate.hpp"
```

- `template <typename F> void for_each_bit(std::uint64_t mask, F f)`<br>立っているビットの位置を昇順に f へ渡す。O(popcount)
- `template <typename F> void for_each_submask(std::uint64_t mask, F f)`<br>mask の部分集合を降順に（最後に 0）f へ渡す。O(2^popcount)
- `template <typename F> void for_each_k_subset(int n, int k, F f)`<br>n ビット中 k ビット立つマスクを昇順に f へ渡す。O(C(n, k))
- `template <typename F> void for_each_supermask(std::uint64_t mask, int n, F f)`<br>n ビットで mask を含むマスクを昇順に f へ渡す。O(2^(n − popcount))
- `std::vector<std::uint64_t> gray_code(int n)`<br>n ビットのグレイコード列を返す。O(2^n)
- `template <typename F> void for_each_product(const std::vector<int>& sizes, F f)`<br>0 <= idx[j] < sizes[j] の全タプルを辞書順に f へ渡す。O(Π sizes)
- `template <typename F> void for_each_combination(int n, int k, F f)`<br>{0..n−1} から k 個の昇順添字列を辞書順に f へ渡す。O(C(n, k) k)
- `template <typename F> void for_each_multicombination(int n, int k, F f)`<br>[0, n) の非減少な長さ k の列を辞書順に f へ渡す。O(件数 × k)
- `template <typename F> void for_each_partition(int n, F f)`<br>n の分割（非増加列）を f へ渡す。O(件数 × n)
- `template <typename F> void for_each_set_partition(int n, F f)`<br>{0..n−1} の集合分割を組番号の列で f へ渡す。O(Bell 数 × n)
- `template <typename F> void for_each_perfect_matching(int n, F f)`<br>偶数 n 人のペア分けを f へ渡す。O((n−1)!! × n)
- `std::uint64_t permutation_rank(const std::vector<int>& p)`<br>順列の辞書順の番号を返す（n <= 20）。O(n log n)
- `std::vector<int> permutation_unrank(int n, std::uint64_t r)`<br>番号 r の長さ n の順列を返す。O(n log n)
