#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/heuristic/annealing.hpp

// SA-03 焼きなまし法（最大化）
//
// R BasicAnnealing(f, time_limit, start_temp, end_temp, calc_score, first)
// - f(const R&) -> R          近傍の候補を返す
// - calc_score(const R&) -> 数値  大きいほど良い
// - time_limit                ミリ秒。> 0
// - 温度は start_temp から end_temp へ経過時間に比例して線形に下げる。start_temp >= end_temp > 0
// - 改善・同点は常に受理、悪化 diff < 0 は確率 exp(diff / temp) で受理
// - 探索中の最良解を返す（最初の解を含む）。時刻取得は反復ごとに 1 回
// 計算量 O(t C)。t は反復数、C は近傍生成と評価の費用

#include <cassert>
#include <cmath>
#include <utility>

#include "../other/timer.hpp"
#include "../random/random.hpp"

namespace amentorimaru {

/// 焼きなまし法（最大化、温度は線形に下げる）で最良解を返す。O(反復数 × 近傍の費用)
template <typename F, typename S, typename R>
R BasicAnnealing(F f, int time_limit, double start_temp, double end_temp, S calc_score, R first) {
  assert(time_limit > 0);
  assert(start_temp >= end_temp && end_temp > 0);
  other::Timer timer;
  R now = first;
  auto now_score = calc_score(now);
  R res = std::move(first);
  auto score = now_score;
  while (true) {
    const long long elapsed = timer();
    if (elapsed >= time_limit) break;
    const double temp = start_temp + (end_temp - start_temp) * static_cast<double>(elapsed) / time_limit;
    R next = f(now);
    auto next_score = calc_score(next);
    const double diff = static_cast<double>(next_score - now_score);
    if (diff >= 0 || std::exp(diff / temp) > random::rnd()) {
      now_score = next_score;
      now = std::move(next);
      if (score < now_score) {
        score = now_score;
        res = now;
      }
    }
  }
  return res;
}

}  // namespace amentorimaru
// END cpp/include/heuristic/annealing.hpp
