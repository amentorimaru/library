# その他（`other/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## other/offline.hpp

OFF-01 平方分割 / OFF-02 Mo 法 / OFF-03 更新付き Mo 法 / OFF-04 rollback Mo 法 / OFF-05 木上の Mo 法

```cpp
#include "other/offline.hpp"
```

- `std::uint64_t hilbert_order(std::uint64_t x, std::uint64_t y, int b)`<br>(x, y)（0 <= x, y < 2^b）の Hilbert 曲線上の順位を返す。O(b)
- **SqrtDecomposition**　`template <typename S, typename Op> struct SqrtDecomposition`<br>平方分割（点更新・区間積）
  - `SqrtDecomposition(const std::vector<S>& v, Op op_, S e_)`<br>列 v、結合的な op、単位元 e から作る。O(n)
  - `void set(int i, S x)`<br>a[i] = x にする。O(√n)
  - `S get(int i) const`<br>a[i] を返す。O(1)
  - `S prod(int l, int r) const`<br>op(a[l], …, a[r−1]) を返す。O(√n)
- **Mo**　`struct Mo`<br>Mo 法（区間質問をまとめて処理する）
  - `explicit Mo(int n_, bool hilbert_ = false)`<br>長さ n で作る（hilbert = true で Hilbert 順）
  - `void add(int l, int r)`<br>質問 [l, r) を追加する。O(1)
  - `template <typename AL, typename AR, typename EL, typename ER, typename O> void run(AL add_left, AR add_right, EL erase_left, ER erase_right, O out) const`<br>窓を左右別の追加・削除関数で動かし、各質問で out(質問番号) を呼ぶ。O((n + q)√n) 回の移動
  - `template <typename A, typename E, typename O> void run(A add_, E erase_, O out) const`<br>左右の区別が無い追加・削除で run する
- **MoWithUpdates**　`struct MoWithUpdates`<br>更新付き Mo 法
  - `explicit MoWithUpdates(int n_)`<br>長さ n で作る
  - `void add_query(int l, int r, int t)`<br>質問 [l, r)（それまでの更新 t 個を適用した時点）を追加する。O(1)
  - `template <typename A, typename E, typename U, typename O> void run(A add_, E erase_, U update, O out) const`<br>add・erase・update(k, L, R)・out を呼びながら全質問を処理する。O(n^(5/3)) 回の移動
- **RollbackMo**　`struct RollbackMo`<br>削除を使わない rollback Mo 法
  - `explicit RollbackMo(int n_)`<br>長さ n で作る
  - `void add(int l, int r)`<br>質問 [l, r) を追加する。O(1)
  - `template <typename AL, typename AR, typename SN, typename RB, typename O> void run(AL add_left, AR add_right, SN snapshot, RB rollback, O out) const`<br>追加・snapshot・rollback・out を呼びながら全質問を処理する。O((n + q)√n) 回の追加
- **TreeMo**　`struct TreeMo`<br>木上の Mo 法（パス上の頂点集合）
  - `template <typename T> explicit TreeMo(const Graph<T>& g, int root = 0)`<br>木 g と根から作る。O(n log n)
  - `int lca(int u, int v) const`<br>LCA を返す。O(log n)
  - `void add(int u, int v)`<br>頂点対 (u, v) のパスの質問を追加する。O(1)
  - `template <typename Tg, typename O> void run(Tg toggle, O out_) const`<br>toggle(v) で頂点の有無を反転しながら、各質問で out(質問番号) を呼ぶ。O((n + q)√n)
- `template <typename I, typename Ap, typename Ch> std::vector<int> parallel_binary_search(int q, int t, I init, Ap apply, Ch check)`<br>並列二分探索。各質問 i が真になる最小の更新数 k を返す（無ければ t + 1）。apply は O(t log t) 回
- `template <typename F> void cdq(int n, F solve)`<br>[l, m) から [m, r) への寄与を solve(l, m, r) で求める分割統治の順に呼ぶ。O(n log n) 回の範囲
- `template <typename T> std::vector<int> dominance_count_3d(const std::vector<std::array<T, 3>>& pts)`<br>各点について 3 座標すべてが以下の他の点の個数を返す。O(n log² n)
- **TimelineSegTree**　`template <typename Op> struct TimelineSegTree`<br>時間軸 Segment Tree（区間で有効な操作を巻き戻しで処理する）
  - `explicit TimelineSegTree(int t_)`<br>時刻 [0, t) で作る
  - `void add(int l, int r, const Op& op)`<br>時刻 [l, r) に有効な操作 op を登録する。O(log t)
  - `template <typename A, typename U, typename L> void run(A apply, U undo, L leaf) const`<br>apply・undo しながら各時刻で leaf(time) を呼ぶ。O(q log t) 回の apply
- `template <typename T, typename St, typename En, typename Bt> void plane_sweep(const std::vector<std::pair<T, T>>& intervals, St on_start, En on_end, Bt between)`<br>区間を座標順に開始・終了し、隣り合う座標の間で between を呼ぶ。O(n log n)
- `template <typename T> std::pair<int, T> max_overlap(const std::vector<std::pair<T, T>>& intervals)`<br>同時に重なる最大個数とその座標を返す。O(n log n)

## other/timer.hpp

TIME-01 単調時計のタイマー / TIME-02 残り時間と進捗率 / TIME-03 区間別の時間配分

```cpp
#include "other/timer.hpp"
```

名前空間 `amentorimaru::other`

- **Timer**　`struct Timer`<br>steady_clock による経過時間タイマー
  - `Timer()`<br>現在時刻から計測を始める
  - `void reset()`<br>計測を今からやり直す。O(1)
  - `long long elapsed() const`<br>経過ミリ秒を返す。O(1)
  - `long long operator()() const`<br>elapsed() と同じ
  - `double elapsed_sec() const`<br>経過秒（double）を返す。O(1)
  - `long long remaining(long long limit) const`<br>max(0, limit − 経過ミリ秒) を返す。O(1)
  - `double progress(long long limit) const`<br>limit ミリ秒に対する進捗率 [0, 1] を返す。O(1)
- `std::vector<long long> deadlines(long long total, const std::vector<double>& weights)`<br>総予算 total ms を重みで按分した各段階の締切（累積）を返す。O(段階数)
- **ThrottledClock**　`struct ThrottledClock`<br>時計を interval 回に 1 回だけ読むタイマー
  - `explicit ThrottledClock(unsigned interval_ = 256)`<br>読む間隔を指定して作る
  - `long long operator()()`<br>経過ミリ秒を返す（間引いた回は直近の値）。O(1)
- **StopCondition**　`struct StopCondition`<br>時間制限か固定反復数で止める判定
  - `explicit StopCondition(long long time_limit_, long long max_iter_ = 0)`<br>制限 time_limit ms と最大反復数（0 なら時間で判定）を指定して作る
  - `bool operator()(long long iter) const`<br>止めるべきなら true を返す。O(1)
- **Profiler**　`template <std::size_t N = 16> struct Profiler`<br>区間 id ごとの累計時間と回数を測る
  - `void start(std::size_t id)`<br>区間 id の計測を始める。O(1)
  - `void stop(std::size_t id)`<br>区間 id の計測を終える。O(1)
  - `void report(std::ostream& os) const`<br>各区間の累計時間と回数を書く。O(N)
