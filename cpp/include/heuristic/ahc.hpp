#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/heuristic/ahc.hpp

// AHC-01 Zobrist hash / AHC-02 世代番号付き配列 / AHC-03 O(1) 挿入削除・ランダム取得集合
// AHC-04 上位 K 件の保持 / AHC-05 固定長メモリプール / AHC-06 小型状態のビットパック
// AHC-07 ロールアウト / AHC-08 モンテカルロ木探索 / AHC-09 遺伝的アルゴリズム
// AHC-10 粒子フィルタ / AHC-11 操作ログの再生
//
// - Zobrist z(n, k)  位置 0..n-1・値 0..k-1 ごとの 64 bit 乱数。z(pos, val) がその乱数、
//     z.hash(a) は値列 a の xor、z.update(h, pos, old, new) は 1 箇所の変更後のハッシュ。衝突はあり得る
// - VersionedArray<T> a(n, init)  a.get(i) / a.set(i, v) / a.clear() で全体を init に戻す（O(1)、
//     32 bit の世代番号が一周したときだけ O(n)）
// - IndexSet s(U)  [0, U) の整数集合。insert / erase（変化したら真）/ contains / random()（非空、一様）/
//     size / operator[]（順序不定）。準備 O(U)、各操作 O(1)
// - TopK<T, Compare = std::less<T>> t(k)  push(x) で大きい方から k 個を保持（k > 0）。
//     size / min()（保持中の最小、非空）/ sorted()（降順）。push O(log(k + 1))
// - MemoryPool<T> p(cap)  alloc() で空き番号（満杯なら -1）、release(id) で返却、p[id] で参照。O(1)。
//     確保時に値は初期化しない（以前の値が残る）
// - BitPack bp(widths)  各項目のビット幅（合計 64 以下、各幅 1..63 または合計 64 の単一項目）。
//     pack(values) / unpack(code) / get(code, i) / set(code, i, v)。値は幅に収まること
// - rollout(state, done, step, eval, max_steps)  done(s) が偽で手数が max_steps 未満の間 step(s)（方策で 1 手進める）、
//     最後に eval(s) を返す。state は値渡しでコピーする
// - Mcts<State, Move>  単一視点の報酬最大化（二人零和なら報酬を手番側に直して渡す）。
//     State の要件  std::vector<Move> legal_moves() const、void apply(const Move&)、bool is_terminal() const
//     search(root, iterations, playout, c) は UCT で iterations 回試行し、訪問回数最大の根の手を返す
//     （合法手なしは assert）。playout(State) -> double は報酬（[0, 1] 程度に揃えると c が効く）
// - genetic_algorithm(pop, fitness, crossover, mutate, stop, elite = 1, tournament = 2)
//     各世代で上位 elite 個を残し、残りを トーナメント選択×2 → crossover(a, b) → mutate(child) で補う。
//     pop は非空。最良個体を返す。fitness が大きいほど良い。1 世代 O(|pop| (費用 + log|pop|))
// - ParticleFilter<P>  particles と正規化済み weights。predict(f) は各粒子を f(p) でその場更新、
//     update(likelihood) は重みに尤度を掛けて正規化（全 0 なら一様に戻す）、effective_size() は 1 / Σw²、
//     resample() は系統抽出で等重みに戻す。各 O(粒子数)
// - replay(init, ops, apply, upto = 全部)  init に ops の先頭 upto 個を順に apply(state, op) した状態。
//     replay_each(init, ops, apply, visit) は各操作の後に visit(step, state) を呼ぶ
// 型の既定: VersionedArray の型を省略すると long long。

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

#include "../random/random.hpp"

namespace amentorimaru {

// [0, n) の一様な添字。n > 0
/// [0, n) の乱数を返す。O(1)
inline std::size_t random_index(std::size_t n) { return static_cast<std::size_t>(random::rng() % n); }

/// Zobrist hash（位置と値ごとの 64 bit 乱数）
struct Zobrist {
  std::size_t k;
  std::vector<std::uint64_t> table;

  /// 位置 n 個・値 k 種の乱数表を作る。O(nk)
  Zobrist(std::size_t n, std::size_t k_) : k(k_), table(n * k_) {
    for (auto& x : table) x = random::rng();
  }
  /// 位置 pos・値 val の乱数を返す。O(1)
  std::uint64_t operator()(std::size_t pos, std::size_t val) const {
    assert(val < k);
    return table[pos * k + val];
  }
  /// 値列 a のハッシュ（xor）を返す。O(n)
  template <typename T>
  std::uint64_t hash(const std::vector<T>& a) const {
    std::uint64_t h = 0;
    for (std::size_t i = 0; i < a.size(); i++) h ^= (*this)(i, static_cast<std::size_t>(a[i]));
    return h;
  }
  /// 1 箇所を old_val から new_val に変えた後のハッシュを返す。O(1)
  std::uint64_t update(std::uint64_t h, std::size_t pos, std::size_t old_val, std::size_t new_val) const {
    return h ^ (*this)(pos, old_val) ^ (*this)(pos, new_val);
  }
};

/// 世代番号で O(1) 全消去できる配列
template <typename T = long long>
struct VersionedArray {
  std::vector<T> val;
  std::vector<std::uint32_t> ver;
  std::uint32_t now = 1;
  T init;

  /// 長さ n・初期値 init で作る。O(n)
  explicit VersionedArray(std::size_t n, T init_ = T{}) : val(n), ver(n, 0), init(init_) {}
  /// 長さを返す。O(1)
  std::size_t size() const { return val.size(); }
  /// a[i] を返す。O(1)
  T get(std::size_t i) const { return ver[i] == now ? val[i] : init; }
  /// a[i] = v にする。O(1)
  void set(std::size_t i, T v) {
    ver[i] = now;
    val[i] = std::move(v);
  }
  /// 全体を init に戻す。O(1)（世代番号が一周したときだけ O(n)）
  void clear() {
    if (++now == 0) {
      std::fill(ver.begin(), ver.end(), 0);
      now = 1;
    }
  }
};

/// O(1) で挿入・削除・ランダム取得できる [0, U) の整数集合
struct IndexSet {
  std::vector<int> items, pos;  // pos[x] = items 内の位置、無ければ -1

  /// [0, u) の空集合を作る。O(u)
  explicit IndexSet(int u) : pos(static_cast<std::size_t>(u), -1) { items.reserve(static_cast<std::size_t>(u)); }
  /// 要素数を返す。O(1)
  int size() const { return static_cast<int>(items.size()); }
  /// 空か。O(1)
  bool empty() const { return items.empty(); }
  /// x を含むか。O(1)
  bool contains(int x) const { return pos[static_cast<std::size_t>(x)] >= 0; }
  /// i 番目の要素（順序不定）を返す。O(1)
  int operator[](int i) const { return items[static_cast<std::size_t>(i)]; }
  /// x を加え、変化したら true。O(1)
  bool insert(int x) {
    if (contains(x)) return false;
    pos[static_cast<std::size_t>(x)] = size();
    items.push_back(x);
    return true;
  }
  /// x を除き、変化したら true。O(1)
  bool erase(int x) {
    if (!contains(x)) return false;
    const int i = pos[static_cast<std::size_t>(x)];
    const int y = items.back();
    items[static_cast<std::size_t>(i)] = y;
    pos[static_cast<std::size_t>(y)] = i;
    items.pop_back();
    pos[static_cast<std::size_t>(x)] = -1;
    return true;
  }
  /// 一様に選んだ要素を返す（非空）。O(1)
  int random() const {
    assert(!items.empty());
    return items[random_index(items.size())];
  }
  /// 全削除する。O(要素数)
  void clear() {
    for (int x : items) pos[static_cast<std::size_t>(x)] = -1;
    items.clear();
  }
};

/// 大きい方から k 個を保持する
template <typename T, typename Compare = std::less<T>>
struct TopK {
  struct Rev {
    Compare cmp;
    bool operator()(const T& a, const T& b) const { return cmp(b, a); }
  };
  std::size_t k;
  std::priority_queue<T, std::vector<T>, Rev> heap;  // top が保持中の最小

  /// k（> 0）を指定して作る
  explicit TopK(std::size_t k_) : k(k_) { assert(k_ > 0); }
  /// 保持数を返す。O(1)
  std::size_t size() const { return heap.size(); }
  /// 保持中の最小を返す（非空）。O(1)
  const T& min() const { return heap.top(); }
  /// x を加え、保持されたら true。O(log k)
  bool push(T x) {
    if (heap.size() < k) {
      heap.push(std::move(x));
      return true;
    }
    if (!Compare{}(heap.top(), x)) return false;
    heap.pop();
    heap.push(std::move(x));
    return true;
  }
  /// 保持中の要素を降順に返す。O(k log k)
  std::vector<T> sorted() const {
    auto h = heap;
    std::vector<T> res;
    while (!h.empty()) {
      res.push_back(h.top());
      h.pop();
    }
    std::reverse(res.begin(), res.end());
    return res;
  }
};

/// 固定長のメモリプール（番号で確保・返却）
template <typename T>
struct MemoryPool {
  std::vector<T> data;
  std::vector<int> free_ids;

  /// 容量 cap で作る。O(cap)
  explicit MemoryPool(int cap) : data(static_cast<std::size_t>(cap)) {
    free_ids.reserve(static_cast<std::size_t>(cap));
    for (int i = cap - 1; i >= 0; i--) free_ids.push_back(i);
  }
  /// 空き番号を返す（満杯なら −1、値は初期化しない）。O(1)
  int alloc() {
    if (free_ids.empty()) return -1;
    const int id = free_ids.back();
    free_ids.pop_back();
    return id;
  }
  /// 番号 id を返却する。O(1)
  void release(int id) { free_ids.push_back(id); }
  /// 空きの数を返す。O(1)
  int available() const { return static_cast<int>(free_ids.size()); }
  /// 番号 id の要素を返す。O(1)
  T& operator[](int id) { return data[static_cast<std::size_t>(id)]; }
  const T& operator[](int id) const { return data[static_cast<std::size_t>(id)]; }
};

/// 小さな状態を 64 bit にビットパックする
struct BitPack {
  std::vector<int> width, offset;

  /// 各項目のビット幅（合計 64 以下）で作る。O(項目数)
  explicit BitPack(const std::vector<int>& widths) : width(widths), offset(widths.size()) {
    int sum = 0;
    for (std::size_t i = 0; i < widths.size(); i++) {
      assert(widths[i] >= 1);
      offset[i] = sum;
      sum += widths[i];
    }
    assert(sum <= 64);
  }
  std::uint64_t mask(std::size_t i) const {
    return width[i] == 64 ? ~std::uint64_t{0} : (std::uint64_t{1} << width[i]) - 1;
  }
  /// code の項目 i を返す。O(1)
  std::uint64_t get(std::uint64_t code, std::size_t i) const { return (code >> offset[i]) & mask(i); }
  /// code の項目 i を v にした値を返す。O(1)
  std::uint64_t set(std::uint64_t code, std::size_t i, std::uint64_t v) const {
    assert((v & ~mask(i)) == 0);
    return (code & ~(mask(i) << offset[i])) | (v << offset[i]);
  }
  /// 値の列を 1 語に詰める。O(項目数)
  template <typename T>
  std::uint64_t pack(const std::vector<T>& values) const {
    assert(values.size() == width.size());
    std::uint64_t code = 0;
    for (std::size_t i = 0; i < values.size(); i++) code = set(code, i, static_cast<std::uint64_t>(values[i]));
    return code;
  }
  /// 1 語を値の列に戻す。O(項目数)
  std::vector<std::uint64_t> unpack(std::uint64_t code) const {
    std::vector<std::uint64_t> res(width.size());
    for (std::size_t i = 0; i < width.size(); i++) res[i] = get(code, i);
    return res;
  }
};

/// done まで step で進め、最後の eval(state) を返す（state はコピー）。O(手数 × 1 手の費用)
template <typename S, typename Done, typename Step, typename Eval>
auto rollout(S state, Done done, Step step, Eval eval, long long max_steps = std::numeric_limits<long long>::max())
    -> decltype(eval(state)) {
  for (long long t = 0; t < max_steps && !done(state); t++) step(state);
  return eval(state);
}

/// モンテカルロ木探索（UCT、報酬最大化）
template <typename State, typename Move>
struct Mcts {
  struct Node {
    int parent;
    Move move;
    std::vector<int> children;
    std::vector<Move> untried;
    double total = 0;
    long long visits = 0;
  };
  std::vector<Node> nodes;

  /// iterations 回試行し、訪問回数最大の根の手を返す。O(iterations × (深さ + playout))
  template <typename Playout>
  Move search(const State& root, long long iterations, Playout playout, double c = 1.41421356237309505) {
    nodes.clear();
    nodes.push_back(Node{-1, Move{}, {}, root.legal_moves(), 0, 0});
    assert(!nodes[0].untried.empty());
    for (long long it = 0; it < iterations; it++) {
      State s = root;
      int v = 0;
      // 選択
      while (nodes[static_cast<std::size_t>(v)].untried.empty() && !nodes[static_cast<std::size_t>(v)].children.empty()) {
        const Node& nd = nodes[static_cast<std::size_t>(v)];
        const double logn = std::log(static_cast<double>(nd.visits));
        int best = -1;
        double best_val = -std::numeric_limits<double>::infinity();
        for (int ch : nd.children) {
          const Node& cn = nodes[static_cast<std::size_t>(ch)];
          const double n = static_cast<double>(cn.visits);
          const double val = cn.total / n + c * std::sqrt(logn / n);
          if (val > best_val) {
            best_val = val;
            best = ch;
          }
        }
        v = best;
        s.apply(nodes[static_cast<std::size_t>(v)].move);
      }
      // 展開
      if (!nodes[static_cast<std::size_t>(v)].untried.empty()) {
        auto& un = nodes[static_cast<std::size_t>(v)].untried;
        const std::size_t i = random_index(un.size());
        Move m = un[i];
        un[i] = un.back();
        un.pop_back();
        s.apply(m);
        const int id = static_cast<int>(nodes.size());
        std::vector<Move> moves;
        if (!s.is_terminal()) moves = s.legal_moves();
        nodes.push_back(Node{v, m, {}, std::move(moves), 0, 0});
        nodes[static_cast<std::size_t>(v)].children.push_back(id);
        v = id;
      }
      // 試行と逆伝播
      const double r = static_cast<double>(playout(std::move(s)));
      for (int u = v; u >= 0; u = nodes[static_cast<std::size_t>(u)].parent) {
        nodes[static_cast<std::size_t>(u)].visits++;
        nodes[static_cast<std::size_t>(u)].total += r;
      }
    }
    int best = -1;
    for (int ch : nodes[0].children) {
      if (best < 0 || nodes[static_cast<std::size_t>(ch)].visits > nodes[static_cast<std::size_t>(best)].visits) best = ch;
    }
    if (best < 0) return nodes[0].untried[0];  // iterations == 0
    return nodes[static_cast<std::size_t>(best)].move;
  }
};

/// 遺伝的アルゴリズムで stop まで世代を進め、最良個体を返す。1 世代 O(|pop| (費用 + log |pop|))
template <typename T, typename Fit, typename Cross, typename Mut, typename Stop>
T genetic_algorithm(std::vector<T> pop, Fit fitness, Cross crossover, Mut mutate, Stop stop, std::size_t elite = 1,
                    std::size_t tournament = 2) {
  assert(!pop.empty());
  assert(tournament >= 1);
  const std::size_t n = pop.size();
  elite = std::min(elite, n);
  using F = decltype(fitness(pop[0]));
  std::vector<std::pair<F, std::size_t>> fit(n);
  auto evaluate = [&]() {
    for (std::size_t i = 0; i < n; i++) fit[i] = {fitness(pop[i]), i};
    std::sort(fit.begin(), fit.end(), [](const auto& a, const auto& b) { return b.first < a.first; });
  };
  auto pick = [&]() -> const T& {
    std::size_t best = random_index(n);  // fit の順位（小さいほど良い）
    for (std::size_t t = 1; t < tournament; t++) best = std::min(best, random_index(n));
    return pop[fit[best].second];
  };
  evaluate();
  for (long long gen = 0; !stop(gen); gen++) {
    std::vector<T> next;
    next.reserve(n);
    for (std::size_t i = 0; i < elite; i++) next.push_back(pop[fit[i].second]);
    while (next.size() < n) {
      T child = crossover(pick(), pick());
      mutate(child);
      next.push_back(std::move(child));
    }
    pop = std::move(next);
    evaluate();
  }
  return pop[fit[0].second];
}

/// 粒子フィルタ（粒子 particles と正規化済みの重み weights）
template <typename P>
struct ParticleFilter {
  std::vector<P> particles;
  std::vector<double> weights;

  /// 粒子の列 init（等重み）で作る。O(粒子数)
  explicit ParticleFilter(std::vector<P> init)
      : particles(std::move(init)), weights(particles.size(), 1.0 / static_cast<double>(particles.size())) {
    assert(!particles.empty());
  }
  /// 各粒子を f(p) でその場更新する。O(粒子数)
  template <typename F>
  void predict(F f) {
    for (auto& p : particles) f(p);
  }
  /// 重みに尤度を掛けて正規化する。O(粒子数)
  template <typename L>
  void update(L likelihood) {
    double sum = 0;
    for (std::size_t i = 0; i < particles.size(); i++) {
      const double l = static_cast<double>(likelihood(static_cast<const P&>(particles[i])));
      assert(l >= 0);
      weights[i] *= l;
      sum += weights[i];
    }
    const double n = static_cast<double>(particles.size());
    for (auto& w : weights) w = sum > 0 ? w / sum : 1.0 / n;
  }
  /// 有効粒子数 1 / Σw² を返す。O(粒子数)
  double effective_size() const {
    double s = 0;
    for (double w : weights) s += w * w;
    return 1.0 / s;
  }
  /// 系統抽出で等重みに戻す。O(粒子数)
  void resample() {
    const std::size_t n = particles.size();
    const double step = 1.0 / static_cast<double>(n);
    double u = random::rnd() * step, acc = weights[0];
    std::vector<P> next;
    next.reserve(n);
    std::size_t j = 0;
    for (std::size_t i = 0; i < n; i++) {
      while (acc < u && j + 1 < n) acc += weights[++j];
      next.push_back(particles[j]);
      u += step;
    }
    particles = std::move(next);
    std::fill(weights.begin(), weights.end(), step);
  }
};

/// state に ops の先頭 upto 個を順に apply した状態を返す。O(upto)
template <typename S, typename Op, typename Apply>
S replay(S state, const std::vector<Op>& ops, Apply apply, std::size_t upto = static_cast<std::size_t>(-1)) {
  upto = std::min(upto, ops.size());
  for (std::size_t i = 0; i < upto; i++) apply(state, ops[i]);
  return state;
}

/// 各操作の後に visit(step, state) を呼びながら全操作を適用する。O(|ops|)
template <typename S, typename Op, typename Apply, typename Visit>
S replay_each(S state, const std::vector<Op>& ops, Apply apply, Visit visit) {
  for (std::size_t i = 0; i < ops.size(); i++) {
    apply(state, ops[i]);
    visit(i + 1, static_cast<const S&>(state));
  }
  return state;
}

}  // namespace amentorimaru
// END cpp/include/heuristic/ahc.hpp
