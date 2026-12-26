# ビット演算（`bit/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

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
