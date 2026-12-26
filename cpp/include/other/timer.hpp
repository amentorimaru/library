#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/other/timer.hpp

// TIME-01 単調時計のタイマー / TIME-02 残り時間と進捗率 / TIME-03 区間別の時間配分
// TIME-04 時計呼び出しの間引き / TIME-05 固定反復数への切替 / TIME-06 処理別の時間計測
//
// - Timer  steady_clock を使うので時刻合わせで逆行しない。elapsed() は生成または reset() からのミリ秒、
//   elapsed_sec() は秒（double）。remaining(limit) = max(0, limit - elapsed)、progress(limit) は [0, 1] の進捗率
// - deadlines(total, weights)  総予算 total ms を重みで按分した各段階の締切（累積、末尾は total）。O(段階数)
// - ThrottledClock c(interval)  c() は interval 回に 1 回だけ時計を読み、それ以外は直近の値（ms）を返す
// - StopCondition s(time_limit, max_iter = 0)  s(iter) は max_iter > 0 なら iter >= max_iter、
//   そうでなければ経過 >= time_limit のとき真。固定反復数で速度差を比べるときに使う
// - Profiler<N> p  p.start(id)・p.stop(id) で区間 id の累計（ナノ秒）と回数を数え、p.report(os) で表示

#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstddef>
#include <ostream>
#include <vector>

namespace amentorimaru {
namespace other {

/// steady_clock による経過時間タイマー
struct Timer {
  std::chrono::steady_clock::time_point start;

  /// 現在時刻から計測を始める
  Timer() { reset(); }
  /// 計測を今からやり直す。O(1)
  void reset() { start = std::chrono::steady_clock::now(); }

  /// 経過ミリ秒を返す。O(1)
  long long elapsed() const {
    auto end = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
  }
  /// elapsed() と同じ
  long long operator()() const { return elapsed(); }
  /// 経過秒（double）を返す。O(1)
  double elapsed_sec() const {
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
  }
  /// max(0, limit − 経過ミリ秒) を返す。O(1)
  long long remaining(long long limit) const { return std::max(0LL, limit - elapsed()); }
  /// limit ミリ秒に対する進捗率 [0, 1] を返す。O(1)
  double progress(long long limit) const {
    assert(limit > 0);
    return std::min(1.0, static_cast<double>(elapsed()) / static_cast<double>(limit));
  }
};

/// 総予算 total ms を重みで按分した各段階の締切（累積）を返す。O(段階数)
inline std::vector<long long> deadlines(long long total, const std::vector<double>& weights) {
  double sum = 0;
  for (double w : weights) {
    assert(w >= 0);
    sum += w;
  }
  assert(!weights.empty() && sum > 0);
  std::vector<long long> res(weights.size());
  double acc = 0;
  for (std::size_t i = 0; i < weights.size(); i++) {
    acc += weights[i];
    res[i] = i + 1 == weights.size() ? total : static_cast<long long>(static_cast<double>(total) * acc / sum);
  }
  return res;
}

/// 時計を interval 回に 1 回だけ読むタイマー
struct ThrottledClock {
  Timer timer;
  unsigned interval, counter = 0;
  long long last = 0;
  /// 読む間隔を指定して作る
  explicit ThrottledClock(unsigned interval_ = 256) : interval(interval_) { assert(interval > 0); }
  /// 経過ミリ秒を返す（間引いた回は直近の値）。O(1)
  long long operator()() {
    if (counter++ % interval == 0) last = timer();
    return last;
  }
};

/// 時間制限か固定反復数で止める判定
struct StopCondition {
  Timer timer;
  long long time_limit, max_iter;
  /// 制限 time_limit ms と最大反復数（0 なら時間で判定）を指定して作る
  explicit StopCondition(long long time_limit_, long long max_iter_ = 0) : time_limit(time_limit_), max_iter(max_iter_) {}
  /// 止めるべきなら true を返す。O(1)
  bool operator()(long long iter) const { return max_iter > 0 ? iter >= max_iter : timer() >= time_limit; }
};

/// 区間 id ごとの累計時間と回数を測る
template <std::size_t N = 16>
struct Profiler {
  using clock = std::chrono::steady_clock;
  std::array<clock::time_point, N> begin_at{};
  std::array<long long, N> total_ns{}, count{};
  /// 区間 id の計測を始める。O(1)
  void start(std::size_t id) {
    assert(id < N);
    begin_at[id] = clock::now();
  }
  /// 区間 id の計測を終える。O(1)
  void stop(std::size_t id) {
    assert(id < N);
    total_ns[id] += std::chrono::duration_cast<std::chrono::nanoseconds>(clock::now() - begin_at[id]).count();
    count[id]++;
  }
  /// 各区間の累計時間と回数を書く。O(N)
  void report(std::ostream& os) const {
    for (std::size_t i = 0; i < N; i++)
      if (count[i]) os << "[" << i << "] " << static_cast<double>(total_ns[i]) / 1e6 << " ms / " << count[i] << " calls\n";
  }
};

}  // namespace other
}  // namespace amentorimaru
// END cpp/include/other/timer.hpp
