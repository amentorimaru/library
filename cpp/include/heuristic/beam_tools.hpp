#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/heuristic/beam_tools.hpp

// BEAM-03 履歴全体の訪問管理 / BEAM-04 親ポインタからの操作列復元 / BEAM-05 差分更新型ビームサーチ
// BEAM-06 多様性を保つ候補選択 / BEAM-07 時間に応じた幅調整 / BEAM-08 多段ビームサーチ / BEAM-09 Chokudai Search
//
// 得点はすべて大きいほど良い。
// - VisitedTable<T>  visit(key, score) は key が未訪問、または既知の得点より大きいとき記録して真。
//     key は 64 bit 整数。期待 O(1)、記憶量は訪問数
// - OpHistory<Op>  add(parent, op) で節点を作り番号を返す（根の親は -1）。path(id) は根から id までの操作列。O(深さ)
// - DiffBeamSearch<State, Op, Score>::run(state, width, depth, dedupe = true)
//     状態を 1 つだけ持ち、探索木を DFS で往復しながら葉を展開する。State の要件
//       void apply(const Op&)  /  void rollback(const Op&)  apply の逆
//       template <class F> void expand(F&& push)  現在の状態から 1 手の候補を push(op, score, hash) で列挙
//     各世代で葉の全候補から得点上位 width 個（dedupe なら hash ごとに最良 1 個）を残す。depth 世代か候補が尽きるまで続け、
//     最後の世代の最良葉までの操作列を返す（深さ 0 なら空）。state は呼出し前の状態に戻る。
//     1 世代 O(木の生存節点数 × 往復費 + 候補数 × (展開費 + 1) + 選抜)
// - diverse_select(cand, key, per_key, width, fill = true)
//     cand を得点降順（operator<）に並べ、key(c) ごとに per_key 個まで最大 width 個を選ぶ。
//     fill なら枠が余ったとき落とした候補から降順に補う。O(M log M)
// - BeamWidthController c(min_w, max_w)
//     record(width, ms) で 1 世代の実測時間を与えると幅 1 あたりの費用を指数平滑で推定する。
//     next(remaining_ms, remaining_depth) は残り時間を残り深さで割った予算に収まる幅を [min_w, max_w] で返す
//     （未計測なら min_w）。estimate_width(remaining_ms, remaining_depth, cost_per_width, min_w, max_w) は単発版。O(1)
// - multi_stage_select(cand, stages)  stages は {評価関数, 幅} の列。段ごとに評価し上位 幅 個に絞る。
//     返り値は最終段の評価の降順。O(Σ (評価費 × 残数) + M log M)
// - chokudai_search(init, max_depth, width, stop)
//     深さ別の最大ヒープを持ち、浅い層から各層 width 個ずつ取り出して展開する周回を stop(round) が真になるか
//     全層が空になるまで繰り返す。候補型は operator<（小さいほど悪い）と search()（子の列）を持つ。
//     深さ max_depth に達した候補の最良を返す（無ければ init）。各展開 O(C + log M)

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

#include "../data_structure/hash_table.hpp"

namespace amentorimaru {

/// 探索履歴全体の訪問管理（キーごとの最良得点）
template <typename T = long long>
struct VisitedTable {
  HashMap<std::uint64_t, T> best;

  /// 記録数を返す。O(1)
  std::size_t size() const { return best.size(); }
  /// key が未訪問か、得点が既知より大きければ記録して true。期待 O(1)
  bool visit(std::uint64_t key, T score) {
    if (T* p = best.find(key)) {
      if (!(*p < score)) return false;
      *p = score;
      return true;
    }
    best.insert(key, score);
    return true;
  }
  /// 全消去する。O(記録数)
  void clear() { best.clear(); }
};

/// 親ポインタ付きの操作履歴
template <typename Op>
struct OpHistory {
  std::vector<int> parent;
  std::vector<Op> op;

  /// 親 par に操作 o の節点を加え、番号を返す（根の親は −1）。O(1)
  int add(int par, Op o) {
    parent.push_back(par);
    op.push_back(std::move(o));
    return static_cast<int>(parent.size()) - 1;
  }
  /// 根から id までの操作列を返す。O(深さ)
  std::vector<Op> path(int id) const {
    std::vector<Op> res;
    for (int v = id; v >= 0; v = parent[static_cast<std::size_t>(v)]) res.push_back(op[static_cast<std::size_t>(v)]);
    std::reverse(res.begin(), res.end());
    return res;
  }
};

/// 状態を 1 つだけ持つ差分更新型ビームサーチ（State は apply・rollback・expand を持つ）
template <typename State, typename Op, typename Score = long long>
struct DiffBeamSearch {
  struct Node {
    int parent;
    Op op;
    Score score;
    std::vector<int> children;
  };
  struct Cand {
    int parent;
    Op op;
    Score score;
    std::uint64_t hash;
  };
  std::vector<Node> nodes;
  std::vector<int> alive;  // 世代番号。現世代の葉の祖先なら最新値
  std::vector<Cand> cand;
  int gen = 0, leaf_depth = 0;

  void dfs(State& state, int v, int d) {
    if (d == leaf_depth) {
      state.expand([&](const Op& op, Score score, std::uint64_t hash) { cand.push_back(Cand{v, op, score, hash}); });
      return;
    }
    auto& ch = nodes[static_cast<std::size_t>(v)].children;
    std::size_t k = 0;
    for (std::size_t i = 0; i < ch.size(); i++) {
      if (alive[static_cast<std::size_t>(ch[i])] == gen) ch[k++] = ch[i];
    }
    ch.resize(k);
    for (std::size_t i = 0; i < ch.size(); i++) {
      const int c = nodes[static_cast<std::size_t>(v)].children[i];
      state.apply(nodes[static_cast<std::size_t>(c)].op);
      dfs(state, c, d + 1);
      state.rollback(nodes[static_cast<std::size_t>(c)].op);
    }
  }

  /// 幅 width・深さ depth で探索し、最良葉までの操作列を返す（state は元に戻る）。1 世代 O(生存節点 × 往復 + 候補数 × 展開)
  std::vector<Op> run(State& state, int width, int depth, bool dedupe = true) {
    assert(width > 0 && depth >= 0);
    nodes.assign(1, Node{-1, Op{}, Score{}, {}});
    alive.assign(1, 0);
    gen = 0;
    std::vector<int> leaves{0};
    for (leaf_depth = 0; leaf_depth < depth; leaf_depth++) {
      cand.clear();
      dfs(state, 0, 0);
      if (dedupe) {
        HashMap<std::uint64_t, std::size_t> idx;
        std::size_t k = 0;
        for (std::size_t i = 0; i < cand.size(); i++) {
          if (std::size_t* p = idx.find(cand[i].hash)) {
            if (cand[*p].score < cand[i].score) cand[*p] = cand[i];
          } else {
            idx.insert(cand[i].hash, k);
            cand[k++] = cand[i];
          }
        }
        cand.resize(k);
      }
      if (cand.empty()) break;
      const std::size_t w = static_cast<std::size_t>(width);
      auto better = [](const Cand& a, const Cand& b) { return b.score < a.score; };
      if (cand.size() > w) {
        std::nth_element(cand.begin(), cand.begin() + static_cast<std::ptrdiff_t>(w - 1), cand.end(), better);
        cand.resize(w);
      }
      gen++;
      leaves.clear();
      for (auto& c : cand) {
        const int id = static_cast<int>(nodes.size());
        nodes.push_back(Node{c.parent, c.op, c.score, {}});
        alive.push_back(gen);
        nodes[static_cast<std::size_t>(c.parent)].children.push_back(id);
        leaves.push_back(id);
        for (int u = c.parent; u >= 0 && alive[static_cast<std::size_t>(u)] != gen; u = nodes[static_cast<std::size_t>(u)].parent) {
          alive[static_cast<std::size_t>(u)] = gen;
        }
      }
    }
    int best = leaves[0];
    for (int v : leaves) {
      if (nodes[static_cast<std::size_t>(best)].score < nodes[static_cast<std::size_t>(v)].score) best = v;
    }
    std::vector<Op> res;
    for (int v = best; v > 0; v = nodes[static_cast<std::size_t>(v)].parent) res.push_back(nodes[static_cast<std::size_t>(v)].op);
    std::reverse(res.begin(), res.end());
    return res;
  }
};

/// 得点降順に key ごと per_key 個まで最大 width 個を選ぶ。O(M log M)
template <typename T, typename Key>
std::vector<T> diverse_select(std::vector<T> cand, Key key, std::size_t per_key, std::size_t width, bool fill = true) {
  std::stable_sort(cand.begin(), cand.end(), [](const T& a, const T& b) { return b < a; });
  std::vector<T> res, rest;
  HashMap<long long, std::size_t> used;
  for (auto& c : cand) {
    if (res.size() >= width) break;
    std::size_t& u = used[static_cast<long long>(key(c))];
    if (u < per_key) {
      u++;
      res.push_back(std::move(c));
    } else if (fill) {
      rest.push_back(std::move(c));
    }
  }
  // res が満たないときは cand を全部走査済みなので、rest がそのまま残りの降順
  for (std::size_t i = 0; i < rest.size() && res.size() < width; i++) res.push_back(std::move(rest[i]));
  return res;
}

/// 残り時間を残り深さで割った予算に収まる幅を返す。O(1)
inline int estimate_width(double remaining_ms, int remaining_depth, double cost_per_width, int min_w, int max_w) {
  assert(min_w >= 1 && min_w <= max_w);
  if (remaining_depth <= 0 || cost_per_width <= 0) return max_w;
  const double w = remaining_ms / static_cast<double>(remaining_depth) / cost_per_width;
  if (!(w > min_w)) return min_w;
  if (w >= max_w) return max_w;
  return static_cast<int>(w);
}

/// 実測時間からビーム幅を調整する
struct BeamWidthController {
  int min_w, max_w;
  double cost = 0;  // 幅 1 あたり ms
  double alpha = 0.5;
  bool measured = false;

  /// 幅の範囲 [min_w, max_w] で作る
  BeamWidthController(int min_w_, int max_w_) : min_w(min_w_), max_w(max_w_) { assert(1 <= min_w_ && min_w_ <= max_w_); }
  /// 幅 width の 1 世代にかかった時間 ms を記録する。O(1)
  void record(int width, double ms) {
    assert(width > 0);
    const double c = ms / width;
    cost = measured ? alpha * c + (1 - alpha) * cost : c;
    measured = true;
  }
  /// 残り時間・残り深さに収まる幅を返す。O(1)
  int next(double remaining_ms, int remaining_depth) const {
    if (!measured) return min_w;
    return estimate_width(remaining_ms, remaining_depth, cost, min_w, max_w);
  }
};

/// {評価関数, 幅} の段ごとに上位へ絞り込む。O(Σ 評価費 × 残数 + M log M)
template <typename T>
std::vector<T> multi_stage_select(std::vector<T> cand,
                                  const std::vector<std::pair<std::function<double(const T&)>, std::size_t>>& stages) {
  std::vector<double> val;
  for (const auto& [eval, w] : stages) {
    std::vector<std::pair<double, std::size_t>> order(cand.size());
    for (std::size_t i = 0; i < cand.size(); i++) order[i] = {eval(cand[i]), i};
    std::stable_sort(order.begin(), order.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    if (order.size() > w) order.resize(w);
    std::vector<T> next;
    next.reserve(order.size());
    for (auto& o : order) next.push_back(std::move(cand[o.second]));
    cand = std::move(next);
  }
  return cand;
}

/// Chokudai Search で深さ max_depth の最良候補を返す。各展開 O(C + log M)
template <typename B, typename Stop>
B chokudai_search(B init, int max_depth, int width, Stop stop) {
  assert(max_depth >= 0 && width > 0);
  std::vector<std::priority_queue<B>> q(static_cast<std::size_t>(max_depth) + 1);
  q[0].push(init);
  const std::size_t D = static_cast<std::size_t>(max_depth);
  for (long long round = 0; !stop(round); round++) {
    bool any = false;
    for (std::size_t d = 0; d < D; d++) {
      for (int k = 0; k < width && !q[d].empty(); k++) {
        any = true;
        B top = q[d].top();
        q[d].pop();
        for (auto& c : top.search()) q[d + 1].push(std::move(c));
      }
    }
    if (!any) break;
  }
  return q[D].empty() ? init : q[D].top();
}

}  // namespace amentorimaru
// END cpp/include/heuristic/beam_tools.hpp
