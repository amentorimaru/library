# ヒューリスティック（`heuristic/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## heuristic/ahc.hpp

AHC-01 Zobrist hash / AHC-02 世代番号付き配列 / AHC-03 O(1) 挿入削除・ランダム取得集合

```cpp
#include "heuristic/ahc.hpp"
```

- `std::size_t random_index(std::size_t n)`<br>[0, n) の乱数を返す。O(1)
- **Zobrist**　`struct Zobrist`<br>Zobrist hash（位置と値ごとの 64 bit 乱数）
  - `Zobrist(std::size_t n, std::size_t k_)`<br>位置 n 個・値 k 種の乱数表を作る。O(nk)
  - `std::uint64_t operator()(std::size_t pos, std::size_t val) const`<br>位置 pos・値 val の乱数を返す。O(1)
  - `template <typename T> std::uint64_t hash(const std::vector<T>& a) const`<br>値列 a のハッシュ（xor）を返す。O(n)
  - `std::uint64_t update(std::uint64_t h, std::size_t pos, std::size_t old_val, std::size_t new_val) const`<br>1 箇所を old_val から new_val に変えた後のハッシュを返す。O(1)
- **VersionedArray**　`template <typename T = long long> struct VersionedArray`<br>世代番号で O(1) 全消去できる配列
  - `explicit VersionedArray(std::size_t n, T init_ = T{})`<br>長さ n・初期値 init で作る。O(n)
  - `std::size_t size() const`<br>長さを返す。O(1)
  - `T get(std::size_t i) const`<br>a[i] を返す。O(1)
  - `void set(std::size_t i, T v)`<br>a[i] = v にする。O(1)
  - `void clear()`<br>全体を init に戻す。O(1)（世代番号が一周したときだけ O(n)）
- **IndexSet**　`struct IndexSet`<br>O(1) で挿入・削除・ランダム取得できる [0, U) の整数集合
  - `explicit IndexSet(int u)`<br>[0, u) の空集合を作る。O(u)
  - `int size() const`<br>要素数を返す。O(1)
  - `bool empty() const`<br>空か。O(1)
  - `bool contains(int x) const`<br>x を含むか。O(1)
  - `int operator[](int i) const`<br>i 番目の要素（順序不定）を返す。O(1)
  - `bool insert(int x)`<br>x を加え、変化したら true。O(1)
  - `bool erase(int x)`<br>x を除き、変化したら true。O(1)
  - `int random() const`<br>一様に選んだ要素を返す（非空）。O(1)
  - `void clear()`<br>全削除する。O(要素数)
- **TopK**　`template <typename T, typename Compare = std::less<T>> struct TopK`<br>大きい方から k 個を保持する
  - `explicit TopK(std::size_t k_)`<br>k（> 0）を指定して作る
  - `std::size_t size() const`<br>保持数を返す。O(1)
  - `const T& min() const`<br>保持中の最小を返す（非空）。O(1)
  - `bool push(T x)`<br>x を加え、保持されたら true。O(log k)
  - `std::vector<T> sorted() const`<br>保持中の要素を降順に返す。O(k log k)
- **MemoryPool**　`template <typename T> struct MemoryPool`<br>固定長のメモリプール（番号で確保・返却）
  - `explicit MemoryPool(int cap)`<br>容量 cap で作る。O(cap)
  - `int alloc()`<br>空き番号を返す（満杯なら −1、値は初期化しない）。O(1)
  - `void release(int id)`<br>番号 id を返却する。O(1)
  - `int available() const`<br>空きの数を返す。O(1)
  - `T& operator[](int id)`<br>番号 id の要素を返す。O(1)
- **BitPack**　`struct BitPack`<br>小さな状態を 64 bit にビットパックする
  - `explicit BitPack(const std::vector<int>& widths)`<br>各項目のビット幅（合計 64 以下）で作る。O(項目数)
  - `std::uint64_t get(std::uint64_t code, std::size_t i) const`<br>code の項目 i を返す。O(1)
  - `std::uint64_t set(std::uint64_t code, std::size_t i, std::uint64_t v) const`<br>code の項目 i を v にした値を返す。O(1)
  - `template <typename T> std::uint64_t pack(const std::vector<T>& values) const`<br>値の列を 1 語に詰める。O(項目数)
  - `std::vector<std::uint64_t> unpack(std::uint64_t code) const`<br>1 語を値の列に戻す。O(項目数)
- `template <typename S, typename Done, typename Step, typename Eval> auto rollout(S state, Done done, Step step, Eval eval, long long max_steps = std::numeric_limits<long long>::max())-> decltype(eval(state))`<br>done まで step で進め、最後の eval(state) を返す（state はコピー）。O(手数 × 1 手の費用)
- **Mcts**　`template <typename State, typename Move> struct Mcts`<br>モンテカルロ木探索（UCT、報酬最大化）
  - `template <typename Playout> Move search(const State& root, long long iterations, Playout playout, double c = 1.41421356237309505)`<br>iterations 回試行し、訪問回数最大の根の手を返す。O(iterations × (深さ + playout))
- `template <typename T, typename Fit, typename Cross, typename Mut, typename Stop> T genetic_algorithm(std::vector<T> pop, Fit fitness, Cross crossover, Mut mutate, Stop stop, std::size_t elite = 1, std::size_t tournament = 2)`<br>遺伝的アルゴリズムで stop まで世代を進め、最良個体を返す。1 世代 O(|pop| (費用 + log |pop|))
- **ParticleFilter**　`template <typename P> struct ParticleFilter`<br>粒子フィルタ（粒子 particles と正規化済みの重み weights）
  - `explicit ParticleFilter(std::vector<P> init)`<br>粒子の列 init（等重み）で作る。O(粒子数)
  - `template <typename F> void predict(F f)`<br>各粒子を f(p) でその場更新する。O(粒子数)
  - `template <typename L> void update(L likelihood)`<br>重みに尤度を掛けて正規化する。O(粒子数)
  - `double effective_size() const`<br>有効粒子数 1 / Σw² を返す。O(粒子数)
  - `void resample()`<br>系統抽出で等重みに戻す。O(粒子数)
- `template <typename S, typename Op, typename Apply> S replay(S state, const std::vector<Op>& ops, Apply apply, std::size_t upto = static_cast<std::size_t>(-1))`<br>state に ops の先頭 upto 個を順に apply した状態を返す。O(upto)
- `template <typename S, typename Op, typename Apply, typename Visit> S replay_each(S state, const std::vector<Op>& ops, Apply apply, Visit visit)`<br>各操作の後に visit(step, state) を呼びながら全操作を適用する。O(|ops|)

## heuristic/annealing.hpp

SA-03 焼きなまし法（最大化）

```cpp
#include "heuristic/annealing.hpp"
```

- `template <typename F, typename S, typename R> R BasicAnnealing(F f, int time_limit, double start_temp, double end_temp, S calc_score, R first)`<br>焼きなまし法（最大化、温度は線形に下げる）で最良解を返す。O(反復数 × 近傍の費用)

## heuristic/beam_tools.hpp

BEAM-03 履歴全体の訪問管理 / BEAM-04 親ポインタからの操作列復元 / BEAM-05 差分更新型ビームサーチ

```cpp
#include "heuristic/beam_tools.hpp"
```

- **VisitedTable**　`template <typename T = long long> struct VisitedTable`<br>探索履歴全体の訪問管理（キーごとの最良得点）
  - `std::size_t size() const`<br>記録数を返す。O(1)
  - `bool visit(std::uint64_t key, T score)`<br>key が未訪問か、得点が既知より大きければ記録して true。期待 O(1)
  - `void clear()`<br>全消去する。O(記録数)
- **OpHistory**　`template <typename Op> struct OpHistory`<br>親ポインタ付きの操作履歴
  - `int add(int par, Op o)`<br>親 par に操作 o の節点を加え、番号を返す（根の親は −1）。O(1)
  - `std::vector<Op> path(int id) const`<br>根から id までの操作列を返す。O(深さ)
- **DiffBeamSearch**　`template <typename State, typename Op, typename Score = long long> struct DiffBeamSearch`<br>状態を 1 つだけ持つ差分更新型ビームサーチ（State は apply・rollback・expand を持つ）
  - `std::vector<Op> run(State& state, int width, int depth, bool dedupe = true)`<br>幅 width・深さ depth で探索し、最良葉までの操作列を返す（state は元に戻る）。1 世代 O(生存節点 × 往復 + 候補数 × 展開)
- `template <typename T, typename Key> std::vector<T> diverse_select(std::vector<T> cand, Key key, std::size_t per_key, std::size_t width, bool fill = true)`<br>得点降順に key ごと per_key 個まで最大 width 個を選ぶ。O(M log M)
- `int estimate_width(double remaining_ms, int remaining_depth, double cost_per_width, int min_w, int max_w)`<br>残り時間を残り深さで割った予算に収まる幅を返す。O(1)
- **BeamWidthController**　`struct BeamWidthController`<br>実測時間からビーム幅を調整する
  - `BeamWidthController(int min_w_, int max_w_)`<br>幅の範囲 [min_w, max_w] で作る
  - `void record(int width, double ms)`<br>幅 width の 1 世代にかかった時間 ms を記録する。O(1)
  - `int next(double remaining_ms, int remaining_depth) const`<br>残り時間・残り深さに収まる幅を返す。O(1)
- `template <typename T> std::vector<T> multi_stage_select(std::vector<T> cand, const std::vector<std::pair<std::function<double(const T&)>, std::size_t>>& stages)`<br>{評価関数, 幅} の段ごとに上位へ絞り込む。O(Σ 評価費 × 残数 + M log M)
- `template <typename B, typename Stop> B chokudai_search(B init, int max_depth, int width, Stop stop)`<br>Chokudai Search で深さ max_depth の最良候補を返す。各展開 O(C + log M)

## heuristic/beamsearch.hpp

BEAM-01 基本ビームサーチ / BEAM-02 世代内ハッシュ重複排除

```cpp
#include "heuristic/beamsearch.hpp"
```

- **Beam**　`struct Beam`<br>候補型の例（score で比較）
- **BeamSearch**　`template <typename B> struct BeamSearch`<br>基本のビームサーチ（que に初期候補を入れ beam_size を決めて run を繰り返す）
  - メンバ　`std::priority_queue<B, std::vector<B>, Greater> que`<br>現世代の候補（最小が top）
  - メンバ　`int beam_size = 0`<br>ビーム幅
  - `bool run()`<br>1 世代進める（子が無ければ false）。O(M (C + log W))
- **HashedBeamSearch**　`template <typename B> struct HashedBeamSearch`<br>世代内のハッシュ重複を除くビームサーチ
  - メンバ　`std::multiset<B> beam_set`<br>現世代の候補（最良は rbegin()）
  - メンバ　`int beam_size = 0`<br>ビーム幅
  - `bool run()`<br>1 世代進める（子が無ければ false）。期待 O(MC + W log W)

## heuristic/local_search.hpp

SA-01 山登り法 / SA-02 多点スタート / SA-04 温度スケジュール / SA-05 初期温度の推定

```cpp
#include "heuristic/local_search.hpp"
```

- `template <typename S, typename N, typename F, typename Stop> S hill_climbing(S init, N neighbor, F score, Stop stop)`<br>山登り法（同点も受理）で最良解を返す。O(反復数 × 近傍の費用)
- `template <typename G, typename Search, typename F> auto multi_start(int trials, G gen, Search search, F score)-> decltype(search(gen(0)))`<br>trials 回 search(gen(trial)) を行い、得点最大の結果を返す
- `double linear_temperature(double t0, double t1, double p)`<br>t0 から t1 へ線形に変わる温度を返す（p は進捗率）。O(1)
- `double exponential_temperature(double t0, double t1, double p)`<br>t0 から t1 へ指数的に変わる温度を返す（p は進捗率）。O(1)
- `double estimate_temperature(const std::vector<double>& worse, double accept_rate)`<br>悪化幅の平均 d で exp(−d / T) = accept_rate となる T を返す。O(標本数)
- **WeightedChoice**　`struct WeightedChoice`<br>重みに比例して添字を選ぶ（線形走査、重みは変更可）
  - `template <typename T> explicit WeightedChoice(const std::vector<T>& weights)`<br>非負の重み列から作る。O(n)
  - `void set(std::size_t i, double x)`<br>重み i を x にする。O(1)
  - `int operator()() const`<br>重みに比例した添字を返す。O(種類数)
- **DiffAnnealer**　`struct DiffAnnealer`<br>差分更新と undo による焼きなまし（time_limit か max_iter で止める）
  - **Result**　`struct Result`<br>結果 {最終得点, 最良得点, 反復数, 受理数}
  - `template <typename Try, typename Undo, typename Temp, typename OnBest> Result run(double score, Try try_move, Undo undo, Temp temp, OnBest on_best) const`<br>try_move・undo・温度 temp で焼きなまし、最良更新ごとに on_best(score) を呼ぶ。O(反復数 × 1 手の費用)
  - `template <typename Try, typename Undo, typename Temp> Result run(double score, Try try_move, Undo undo, Temp temp) const`<br>on_best なしで焼きなます
- **BestKeeper**　`template <typename S, typename T = double> struct BestKeeper`<br>最良の状態と得点を保存する
  - `bool has() const`<br>一度でも更新されたか。O(1)
  - `bool update(const S& state, const T& score)`<br>score が最良より大きければ状態をコピーして true。O(状態のコピー)
- **AcceptanceStats**　`struct AcceptanceStats`<br>受理率の集計
  - `void add(bool ok)`<br>1 回の試行（受理したか）を数える。O(1)
  - `double rate() const`<br>受理率を返す（試行 0 なら 0）。O(1)
  - `void reset()`<br>0 に戻す。O(1)
- **TabuList**　`struct TabuList`<br>タブーリスト（操作 ID を一定期間禁止する）
  - `TabuList(int n, long long tenure_)`<br>操作 n 種・禁止期間 tenure で作る。O(n)
  - `void add(int op, long long iter)`<br>操作 op を反復 iter から tenure の間禁止する。O(1)
  - `bool allowed(int op, long long iter) const`<br>操作 op が反復 iter で禁止中でないか。O(1)
- `template <typename S, typename D, typename R, typename F, typename Stop> S large_neighborhood_search(S init, D destroy, R repair, F score, Stop stop)`<br>大近傍探索（destroy → repair が現在以上なら移る）で最良解を返す。反復ごとに破壊費 + 修復費
