# 乱数（`random/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## random/random.hpp

RNG-02〜07 乱数

```cpp
#include "random/random.hpp"
```

名前空間 `amentorimaru::random`

- `u64 rng()`<br>64 bit の乱数を返す。O(1)
- `u64 get_state()`<br>乱数器の状態を返す。O(1)
- `void set_state(u64 x)`<br>乱数器の状態を x（非零）にする。O(1)
- `i64 rng(i64 l, i64 r)`<br>閉区間 [l, r] の整数を返す。O(1)
- `i64 randint(i64 l, i64 r)`<br>半開区間 [l, r) の整数を返す。O(1)
- `std::vector<i64> randset(i64 l, i64 r, i64 n)`<br>[l, r) から重複なく n 個を昇順で返す。期待 O(n log n)
- `double rnd()`<br>[0, 1) の実数を返す。O(1)
- `double rnd(double l, double r)`<br>[l, r) の実数を返す。O(1)
- `template <typename T> void randshf(std::vector<T>& v)`<br>v をその場でシャッフルする。O(n)
- `std::vector<int> random_permutation(int n)`<br>0..n−1 の一様な順列を返す。O(n)
- **WeightedSampler**　`struct WeightedSampler`<br>重みに比例して添字を抽選する
  - `template <typename T> explicit WeightedSampler(const std::vector<T>& w)`<br>非負の重み列 w から作る。O(n)
  - `int operator()() const`<br>重みに比例した添字を返す。O(log n)
- `double normal(double mean = 0.0, double sd = 1.0)`<br>正規乱数を返す。O(1)

## random/seed.hpp

RNG-01 固定 seed・可変 seed の切替

```cpp
#include "random/seed.hpp"
```

名前空間 `amentorimaru::internal`

- `unsigned long long non_deterministic_seed()`<br>時計などから作った seed を返す
- `unsigned long long deterministic_seed()`<br>固定の seed を返す
- `unsigned long long seed()`<br>LOCAL_TEST なら固定、それ以外は時計由来の seed を返す（RANDOMIZED_SEED で常に時計由来）
