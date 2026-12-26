# 探索（`search/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## search/binary_search.hpp

SEARCH-01 整数二分探索 / SEARCH-02 実数二分探索

```cpp
#include "search/binary_search.hpp"
```

- `template <typename T, typename F> T bin_search(T ok, T ng, F pred)`<br>pred(ok) が真・pred(ng) が偽のとき、境界の ok 側を返す（ok > ng も可）。O(log |ok − ng|) 回の評価
- `template <typename F> double bin_search_real(double ok, double ng, F pred, int iter = 100)`<br>実数の二分探索で境界の ok 側を返す。iter 回の評価

## search/search.hpp

SEARCH-03 指数探索 / SEARCH-04 整数凸関数の最小化 / SEARCH-05 黄金分割探索

```cpp
#include "search/search.hpp"
```

- `template <typename T, typename F> std::pair<T, T> exponential_search(T lo, F pred)`<br>lo から幅を倍々に広げ、pred が偽から真に変わる境界を挟む {ng, ok} を返す。O(log 距離) 回の評価
- `template <typename T, typename F> auto convex_min(T l, T r, F f)`<br>[l, r] で離散凸な f の最小点 {x, f(x)} を返す。O(log 幅) 回の評価
- `template <typename F> double golden_section_min(double l, double r, F f, int iter = 100)`<br>単峰な実関数の近似最小点を返す（黄金分割探索）。iter + 2 回の評価
- `template <typename T> int lower_index(const std::vector<T>& v, const T& x)`<br>昇順の v で x 未満の個数を返す。O(log n)
- `template <typename T> int upper_index(const std::vector<T>& v, const T& x)`<br>昇順の v で x 以下の個数を返す。O(log n)
- `template <typename CanPush, typename Push, typename Pop> std::vector<int> two_pointers(int n, CanPush can_push, Push push, Pop pop)`<br>しゃくとり法で各左端 l の最大の右端 r を返す。O(n)
- `std::optional<std::uint64_t> subset_sum(const std::vector<long long>& a, long long target)`<br>和が target になる部分集合のマスクを返す（n <= 40、無ければ nullopt）。O(n 2^(n/2))
- `template <typename T, typename F> std::pair<long long, long long> floyd_cycle(const T& x0, F f)`<br>x0 から f を繰り返す列の {周期前の長さ mu, 周期 lambda} を返す。O(mu + lambda) 回の遷移
- **Doubling**　`template <typename T, typename Op> struct Doubling`<br>ダブリング（k 回移動した先と通過した重みの積）
  - `Doubling(const std::vector<int>& next, const std::vector<T>& weight, Op op_, T e_, long long K)`<br>遷移 next・重み weight・op・単位元 e・最大回数 K で作る。O(n log K)
  - `std::pair<int, T> query(int v, long long k) const`<br>v から k 回移動した {状態, 重みの積} を返す。O(log k)
