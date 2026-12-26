# DP（`dp/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## dp/dp.hpp

DP-01 LIS と復元 / DP-02 最長共通部分列と復元 / DP-03 編集距離 / DP-04 部分和 bitset

```cpp
#include "dp/dp.hpp"
```

- `template <typename T> std::vector<int> lis(const std::vector<T>& a, bool strict = true)`<br>最長増加部分列の添字列を返す（strict = false で非減少）。O(n log n)
- `template <typename C> C lcs(const C& a, const C& b)`<br>最長共通部分列を返す（vector か string）。O(nm)
- `template <typename C> int edit_distance(const C& a, const C& b)`<br>編集距離を返す。O(nm)
- `template <typename T> std::vector<char> subset_sums(const std::vector<T>& a, int S)`<br>部分和として作れる 0..S の各値かを返す（a は非負）。O(nS / 64)
- `template <typename W, typename V> V knapsack_by_weight(const std::vector<W>& w, const std::vector<V>& v, W cap)`<br>0-1 ナップサックの重さ cap 以下での価値の最大を返す。O(n cap)
- `template <typename W, typename V> V knapsack_by_value(const std::vector<W>& w, const std::vector<V>& v, W cap)`<br>価値で DP する 0-1 ナップサック（価値は非負整数）。O(n Σv)
- `template <typename T> T tsp(const std::vector<std::vector<T>>& dist)`<br>巡回セールスマン（0 から全頂点を回って戻る最小費用）を返す。O(n² 2^n)
- `template <typename Count = long long, typename Next, typename Accept> Count digit_dp(const std::string& upper, int states, int init, Next next, Accept accept, int base = 10)`<br>upper 以下の数字列のうち状態遷移で accept になる個数を返す（桁 DP）。O(桁数 × 状態数 × 基数)
- `template <typename T> long long largest_rectangle(const std::vector<T>& h)`<br>ヒストグラムの最大長方形の面積を返す。O(n)
- `template <typename F> long long largest_rectangle(int H, int W, F ok)`<br>ok なマスだけからなる最大長方形の面積を返す。O(HW)

## dp/dp_extra.hpp

DP-07 個数制限付きナップサック / DP-10 区間 DP / DP-11 連結性を管理する輪郭 DP / DP-12 最大部分配列和

```cpp
#include "dp/dp_extra.hpp"
```

- `template <typename T> T bounded_knapsack(const std::vector<int>& w, const std::vector<T>& v, const std::vector<long long>& c, int W)`<br>個数制限付きナップサックの価値の最大を返す。O(nW)
- `template <typename T0 = void, typename F> auto interval_dp(int n, F cost)`<br>区間 DP の表 dp[l][r] = min dp[l][m] + dp[m][r] + cost(l, m, r) を返す。O(n³)
- `std::vector<char> normalize_labels(const std::vector<char>& s)`<br>輪郭 DP の連結成分ラベルを出現順に付け直す。O(W)
- `template <typename Count = long long, typename Ok> Count count_connected_subsets(int H, int W, Ok ok)`<br>ok なマスから選ぶ空でない連結な部分集合の個数を返す（輪郭 DP）。O(HW × 状態数 × W)
- `template <typename T> std::tuple<T, int, int> max_subarray(const std::vector<T>& a)`<br>空でない連続区間の最大和 {和, l, r} を返す。O(n)
- `template <typename T> T optimal_bst(const std::vector<T>& p)`<br>最適二分探索木の Σ p[i] (深さ + 1) の最小値を返す。O(n²)

## dp/optimization.hpp

OPT-01 単調 Convex Hull Trick / OPT-02 動的 Convex Hull Trick / OPT-03 Li Chao Tree / OPT-04 線分追加 Li Chao Tree

```cpp
#include "dp/optimization.hpp"
```

- **MonotoneCHT**　`template <typename T = long long> struct MonotoneCHT`<br>傾きが単調な順に直線を加える Convex Hull Trick（最小値）
  - `void add(T a, T b)`<br>直線 ax + b を加える（a は単調非増加の順）。償却 O(1)
  - `T query(T x) const`<br>x での最小値を返す。O(log n)
  - `T query_monotone(T x)`<br>x が単調非減少の順で最小値を返す。償却 O(1)
  - `bool empty() const`<br>空か。O(1)
- **DynamicCHT**　`template <typename T = long long> struct DynamicCHT`<br>任意の順に直線を加える Convex Hull Trick（最小値）
  - `void add(T a, T b)`<br>直線 ax + b を加える。償却 O(log n)
  - `T query(T x) const`<br>x での最小値を返す。O(log n)
  - `bool empty() const`<br>空か。O(1)
- **LiChaoTree**　`template <typename T = long long> struct LiChaoTree`<br>整数 x ∈ [lo, hi) の直線・線分の最小値（Li Chao Tree）
  - `LiChaoTree(long long lo_, long long hi_)`<br>範囲 [lo, hi) で作る
  - `void add_line(T a, T b)`<br>直線 ax + b を加える。O(log U)
  - `void add_segment(long long l, long long r, T a, T b)`<br>x ∈ [l, r) だけで有効な線分を加える。O(log² U)
  - `T query(long long x) const`<br>x での最小値を返す（無ければ max）。O(log U)
- **SlopeTrick**　`template <typename T = long long> struct SlopeTrick`<br>凸区分線形関数（Slope Trick、初期 0）
  - `T min() const`<br>最小値を返す。O(1)
  - `std::pair<T, T> argmin() const`<br>最小値を取る区間 {L, R} を返す。O(1)
  - `void add_const(T c)`<br>定数 c を加える。O(1)
  - `void add_x_minus_a(T a)`<br>max(0, x − a) を加える。O(log n)
  - `void add_a_minus_x(T a)`<br>max(0, a − x) を加える。O(log n)
  - `void add_abs(T a)`<br>|x − a| を加える。O(log n)
  - `void prefix_min()`<br>f(x) ← min_{y <= x} f(y)。O(1)
  - `void suffix_min()`<br>f(x) ← min_{y >= x} f(y)。O(1)
  - `void sliding_min(T a, T b)`<br>f(x) ← min_{x−b <= y <= x−a} f(y)（a <= b）。O(1)
  - `void shift(T a)`<br>f(x) ← f(x − a)。O(1)
  - `T get(T x) const`<br>f(x) を返す。O(n)
- `template <typename T, typename F> std::vector<T> divide_and_conquer_dp(const std::vector<T>& prev, F cost)`<br>next[i] = min_{j<i} prev[j] + cost(j, i) を分割統治で返す（最適 j が単調）。O(n log n) 回の評価
- `template <typename T0 = void, typename F> auto knuth_dp(int n, F cost)`<br>区間 DP を Knuth 最適化で解き dp[0][n] を返す。O(n²)
- `template <typename F> std::vector<int> monotone_minima(int n, int m, F f)`<br>各行の最小値の列を返す（最小列が単調）。O(n + m log n) 回の評価
- `template <typename F> std::vector<int> smawk(int n, int m, F f)`<br>全単調な行列の各行の最小列を返す（SMAWK）。O(n + m) 回の評価
- `template <typename T, typename S> T aliens(long long k, S solve, T lo, T hi)`<br>回数ちょうど k の最適値を Alien DP で返す（g が離散凸）。O(log(hi − lo)) 回の solve
- `template <typename T> std::vector<T> min_plus_convex(const std::vector<T>& a, const std::vector<T>& b)`<br>凸列どうしの (min, +) 畳み込みを返す。O(n + m)
- `template <typename T0 = void, typename F> auto larsch(int n, F f)`<br>dp[j] = min_{i<j} dp[i] + f(i, j)（f は Monge）の表を返す。O(n log n) 回の評価
