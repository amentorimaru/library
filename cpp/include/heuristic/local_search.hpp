#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/heuristic/local_search.hpp

// SA-01 山登り法 / SA-02 多点スタート / SA-04 温度スケジュール / SA-05 初期温度の推定
// SA-06 近傍の重み付き選択 / SA-07 差分更新と undo / SA-08 ベスト解の保存 / SA-09 受理率の集計
// SA-10 タブー探索 / SA-11 大近傍探索
//
// すべて最大化。stop(iter) は反復数 iter（0 始まり）を受け取り、真なら打ち切る（other::StopCondition が使える）。
//
// - hill_climbing(init, neighbor, score, stop)
//     neighbor(const S&) -> S の候補が現在以上の得点なら移る（同点も受理）。最良解を返す。O(t C)
// - multi_start(trials, gen, search, score)
//     trial = 0..trials-1 について search(gen(trial)) を行い、得点最大の結果を返す（同点は先の試行）。trials > 0
// - linear_temperature(t0, t1, p) = t0 + (t1 - t0) p
//   exponential_temperature(t0, t1, p) = t0 (t1 / t0)^p。t0, t1 > 0、p ∈ [0, 1] は進捗率。O(1)
// - estimate_temperature(worse, accept_rate)
//     悪化幅の標本 worse（符号は問わず絶対値を使う）の平均 d に対し、exp(-d / T) = accept_rate となる T。
//     0 < accept_rate < 1、標本は非空で平均が正。O(標本数)
// - WeightedChoice c(weights)  非負の重み（総和は正）。c() は重みに比例した添字を線形走査で返す。
//     set(i, w) で重みを変えられる（総和は O(1) で追従）。抽選 O(種類数)
// - DiffAnnealer::run(score, try_move, undo, temp, stop, on_best)
//     try_move() は状態をその場で変更し得点差（新 - 旧）を返す。棄却時は undo() で直前の変更を戻す。
//     temp(p) は進捗率 p ∈ [0, 1] の温度（p は stop と同じ時間予算から time_limit 指定時のみ計算）。
//     改善・同点は受理、悪化 d < 0 は確率 exp(d / temp) で受理。最良更新時に on_best(score) を呼ぶ（SA-08 の保存用）。
//     返り値 {最終得点, 最良得点, 反復数, 受理数}。時刻は check_interval 回ごとに読む
// - BestKeeper<S, T>  update(state, score) は score が最良より大きいときだけ状態をコピーして真。
//     has() 未更新なら偽。best / best_score を直接読む
// - AcceptanceStats  add(accepted) で数え、trials / accepted / rate()（試行 0 なら 0）。reset() で 0 に戻す
// - TabuList t(n, tenure)  操作 ID 0..n-1。add(op, iter) で iter + tenure 未満の反復の間 op を禁止。
//     allowed(op, iter) は禁止中でなければ真。O(1)
// - large_neighborhood_search(init, destroy, repair, score, stop)
//     候補 repair(destroy(現在解)) が現在以上の得点なら移る。最良解を返す。反復ごとに 破壊費＋修復費

#include <cassert>
#include <cmath>
#include <cstddef>
#include <utility>
#include <vector>

#include "../other/timer.hpp"
#include "../random/random.hpp"

namespace amentorimaru {

/// 山登り法（同点も受理）で最良解を返す。O(反復数 × 近傍の費用)
template <typename S, typename N, typename F, typename Stop>
S hill_climbing(S init, N neighbor, F score, Stop stop) {
  auto now_score = score(init);
  for (long long iter = 0; !stop(iter); iter++) {
    S next = neighbor(init);
    auto next_score = score(next);
    if (!(next_score < now_score)) {
      init = std::move(next);
      now_score = next_score;
    }
  }
  return init;
}

/// trials 回 search(gen(trial)) を行い、得点最大の結果を返す
template <typename G, typename Search, typename F>
auto multi_start(int trials, G gen, Search search, F score) -> decltype(search(gen(0))) {
  assert(trials > 0);
  auto best = search(gen(0));
  auto best_score = score(best);
  for (int t = 1; t < trials; t++) {
    auto cur = search(gen(t));
    auto cur_score = score(cur);
    if (best_score < cur_score) {
      best = std::move(cur);
      best_score = cur_score;
    }
  }
  return best;
}

/// t0 から t1 へ線形に変わる温度を返す（p は進捗率）。O(1)
inline double linear_temperature(double t0, double t1, double p) { return t0 + (t1 - t0) * p; }

/// t0 から t1 へ指数的に変わる温度を返す（p は進捗率）。O(1)
inline double exponential_temperature(double t0, double t1, double p) {
  assert(t0 > 0 && t1 > 0);
  return t0 * std::pow(t1 / t0, p);
}

/// 悪化幅の平均 d で exp(−d / T) = accept_rate となる T を返す。O(標本数)
inline double estimate_temperature(const std::vector<double>& worse, double accept_rate) {
  assert(!worse.empty());
  assert(0 < accept_rate && accept_rate < 1);
  double sum = 0;
  for (double d : worse) sum += std::abs(d);
  const double mean = sum / static_cast<double>(worse.size());
  assert(mean > 0);
  return -mean / std::log(accept_rate);
}

/// 重みに比例して添字を選ぶ（線形走査、重みは変更可）
struct WeightedChoice {
  std::vector<double> w;
  double total = 0;

  WeightedChoice() = default;
  /// 非負の重み列から作る。O(n)
  template <typename T>
  explicit WeightedChoice(const std::vector<T>& weights) : w(weights.size()) {
    for (std::size_t i = 0; i < weights.size(); i++) set(i, static_cast<double>(weights[i]));
  }
  /// 重み i を x にする。O(1)
  void set(std::size_t i, double x) {
    assert(x >= 0);
    total += x - w[i];
    w[i] = x;
  }
  /// 重みに比例した添字を返す。O(種類数)
  int operator()() const {
    assert(total > 0);
    double x = random::rnd() * total;
    std::size_t last = 0;
    for (std::size_t i = 0; i < w.size(); i++) {
      if (w[i] <= 0) continue;
      if (x < w[i]) return static_cast<int>(i);
      x -= w[i];
      last = i;
    }
    return static_cast<int>(last);  // 丸め誤差で末尾を越えた場合
  }
};

/// 差分更新と undo による焼きなまし（time_limit か max_iter で止める）
struct DiffAnnealer {
  long long time_limit = 0;    // ms。温度の進捗率の分母
  long long max_iter = 0;      // > 0 なら反復数で止め、進捗率も反復数で測る
  int check_interval = 64;     // 時刻を読む間隔

  /// 結果 {最終得点, 最良得点, 反復数, 受理数}
  struct Result {
    double score, best_score;
    long long iterations, accepted;
  };

  /// try_move・undo・温度 temp で焼きなまし、最良更新ごとに on_best(score) を呼ぶ。O(反復数 × 1 手の費用)
  template <typename Try, typename Undo, typename Temp, typename OnBest>
  Result run(double score, Try try_move, Undo undo, Temp temp, OnBest on_best) const {
    assert(time_limit > 0 || max_iter > 0);
    assert(check_interval > 0);
    other::Timer timer;
    Result res{score, score, 0, 0};
    double p = 0;
    double t = temp(0.0);
    for (long long iter = 0;; iter++) {
      if (max_iter > 0) {
        if (iter >= max_iter) break;
        if (iter % check_interval == 0) {
          p = static_cast<double>(iter) / static_cast<double>(max_iter);
          t = temp(p);
        }
      } else if (iter % check_interval == 0) {
        const long long e = timer();
        if (e >= time_limit) break;
        p = static_cast<double>(e) / static_cast<double>(time_limit);
        t = temp(p);
      }
      res.iterations++;
      const double d = static_cast<double>(try_move());
      if (d >= 0 || std::exp(d / t) > random::rnd()) {
        res.accepted++;
        res.score += d;
        if (res.best_score < res.score) {
          res.best_score = res.score;
          on_best(res.score);
        }
      } else {
        undo();
      }
    }
    return res;
  }
  /// on_best なしで焼きなます
  template <typename Try, typename Undo, typename Temp>
  Result run(double score, Try try_move, Undo undo, Temp temp) const {
    return run(score, try_move, undo, temp, [](double) {});
  }
};

/// 最良の状態と得点を保存する
template <typename S, typename T = double>
struct BestKeeper {
  S best{};
  T best_score{};
  bool found = false;

  /// 一度でも更新されたか。O(1)
  bool has() const { return found; }
  /// score が最良より大きければ状態をコピーして true。O(状態のコピー)
  bool update(const S& state, const T& score) {
    if (found && !(best_score < score)) return false;
    best = state;
    best_score = score;
    found = true;
    return true;
  }
};

/// 受理率の集計
struct AcceptanceStats {
  long long trials = 0, accepted = 0;
  /// 1 回の試行（受理したか）を数える。O(1)
  void add(bool ok) {
    trials++;
    if (ok) accepted++;
  }
  /// 受理率を返す（試行 0 なら 0）。O(1)
  double rate() const { return trials == 0 ? 0.0 : static_cast<double>(accepted) / static_cast<double>(trials); }
  /// 0 に戻す。O(1)
  void reset() { trials = accepted = 0; }
};

/// タブーリスト（操作 ID を一定期間禁止する）
struct TabuList {
  std::vector<long long> until;
  long long tenure;

  /// 操作 n 種・禁止期間 tenure で作る。O(n)
  TabuList(int n, long long tenure_) : until(static_cast<std::size_t>(n), 0), tenure(tenure_) { assert(tenure_ >= 0); }
  /// 操作 op を反復 iter から tenure の間禁止する。O(1)
  void add(int op, long long iter) { until[static_cast<std::size_t>(op)] = iter + tenure; }
  /// 操作 op が反復 iter で禁止中でないか。O(1)
  bool allowed(int op, long long iter) const { return iter >= until[static_cast<std::size_t>(op)]; }
};

/// 大近傍探索（destroy → repair が現在以上なら移る）で最良解を返す。反復ごとに破壊費 + 修復費
template <typename S, typename D, typename R, typename F, typename Stop>
S large_neighborhood_search(S init, D destroy, R repair, F score, Stop stop) {
  auto now_score = score(init);
  for (long long iter = 0; !stop(iter); iter++) {
    S next = repair(destroy(init));
    auto next_score = score(next);
    if (!(next_score < now_score)) {
      init = std::move(next);
      now_score = next_score;
    }
  }
  return init;
}

}  // namespace amentorimaru
// END cpp/include/heuristic/local_search.hpp
