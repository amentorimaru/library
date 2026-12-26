# テスト補助（`testing/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## testing/testing.hpp

TEST-01 小規模全探索との比較 / TEST-02 失敗 seed の再現 / TEST-03 反例の縮小 / TEST-04 ランダム木

```cpp
#include "testing/testing.hpp"
```

名前空間 `amentorimaru::testing`

- 別名　`using Rng = std::mt19937_64`<br>乱数器の型（std::mt19937_64）
- `int uniform_int(Rng& rng, int lo, int hi)`<br>[lo, hi] の整数を返す。O(1)
- `template <typename Gen> auto gen_with_seed(Gen gen, std::uint64_t seed)`<br>seed で初期化した乱数器で gen を呼んだ入力を返す（失敗 seed の再現）
- `template <typename Gen, typename Naive, typename Fast> auto find_counterexample(Gen gen, Naive naive, Fast fast, int trials, std::uint64_t first_seed = 0)-> std::optional<std::pair<std::uint64_t, decltype(gen(std::declval<Rng&>()))>>`<br>naive と fast の結果が違う最初の {seed, 入力} を返す（無ければ nullopt）。O(trials × 1 回の比較)
- `template <typename T, typename Fails> std::vector<T> shrink(std::vector<T> input, Fails fails)`<br>fails が真のまま要素を削って最小に近い失敗例を返す
- `std::vector<std::pair<int, int>> random_tree(int n, Rng& rng)`<br>n 頂点のランダムな木の辺を返す。O(n)
- `std::vector<std::pair<int, int>> random_connected_graph(int n, long long m, Rng& rng)`<br>n 頂点 m 辺の連結な単純無向グラフの辺を返す。O(n²)
- `std::vector<std::pair<int, int>> random_dag(int n, long long m, Rng& rng)`<br>n 頂点 m 辺のランダム DAG の辺を返す。O(n²)
- `std::string random_string(int n, const std::string& alphabet, Rng& rng)`<br>alphabet の文字からなる長さ n の文字列を返す。O(n)
- `bool approx_equal(double a, double b, double abs_eps, double rel_eps)`<br>絶対誤差か相対誤差の範囲で等しいか。O(1)
- `template <typename F> double benchmark_ms(F f, int t = 7)`<br>f を t 回測った時間の中央値（ミリ秒）を返す
