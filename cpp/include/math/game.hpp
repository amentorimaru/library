#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/game.hpp

// GAME-01 Grundy 数 / GAME-02 有向グラフ上の勝敗と引き分け / GAME-03 Nim / GAME-04 Misère Nim
// GAME-05 不偏ゲームの直和 / GAME-06 Fibonacci 高速倍加 / GAME-07 等比数列和 / GAME-08 一次分数変換の合成
// GAME-09 連分数
//
// - grundy(moves)  moves[v] は状態 v から動ける状態の列（有限 DAG）。各状態の Grundy 数。時刻印つき mex で O(n + m)
// - solve_game(moves)  手番の者が動けなければ負けのゲームを有向グラフ（閉路可）で解く。
//   各状態について手番側から見た 1（勝ち）、-1（負け）、0（引き分け＝永久に続く）。後退解析で O(n + m)
// - nim_first_wins(piles)  通常 Nim で先手が勝つか（xor が非零）。O(n)
// - misere_nim_first_wins(piles)  最後の石を取った方が負け。全山が 1 以下なら 1 の山の数が偶数で先手勝ち、
//   それ以外は通常 Nim と同じ。O(n)
// - grundy_sum(gs)  不偏ゲームの直和の Grundy 数（xor）。直和で先手が勝つのは非零のとき
// - fibonacci(k, m)  {F(k) mod m, F(k+1) mod m}（F(0) = 0, F(1) = 1、m >= 1）。高速倍加で O(log k)
// - geometric_sum(a, r, k, m)  整数 4 引数。a + a r + … + a r^(k-1) を mod m で（割り算なし、1 <= m < 2^64）。
//   第 4 引数は常に法。a, r は負でもよく、整数型は混在してよい。結果は 0..m-1 の uint64_t。O(log k)
//   geometric_sum<T>(a, r, k)  3 引数。任意の環 T（modint など T(1) を持つ型）で同じ和。O(log k) 回の乗算
//   geometric_sum_with_one(a, r, k, one)  単位元 one を明示する環用（行列など）。
//   移行：以前の geometric_sum(a, r, k, one) は geometric_sum_with_one(a, r, k, one) と書く
// - LinearFractional<T> f{a, b, c, d}  x ↦ (a x + b) / (c x + d)。f.compose(g) は「g の後に f」= f(g(x)) の係数。
//   compose_all(fs) は fs[0] を最初に適用する合成（約分はしない）。O(n)
// - continued_fraction(p, q)  p / q（p >= 0、q >= 1）の連分数係数 [a0; a1, …]。O(log min(p, q))
//   convergents(cf)  近似分数 p_k / q_k の列（{p_k, q_k}）
// 型の既定: LinearFractional<T> の T を省略すると long long。LinearFractional f{1, 2, 3, 4} は
// C++17・C++20 とも LinearFractional<long long>（型は std::common_type で決めた共通型に default_sum_t をかける（整数だけなら long long、double を含めば double、float だけなら float、long double を含めば long double））。fibonacci(k) の法を省略すると 998244353。

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <utility>
#include <vector>

#include "../base/types.hpp"

namespace amentorimaru {

/// 有限 DAG の各状態の Grundy 数を返す（moves[v] は v から動ける状態）。O(n + m)
inline std::vector<int> grundy(const std::vector<std::vector<int>>& moves) {
  const std::size_t n = moves.size();
  std::vector<int> g(n, -1), mark(n + 1, -1);
  std::vector<char> on(n, 0);
  std::vector<std::pair<int, std::size_t>> st;
  int stamp = 0;
  for (std::size_t s = 0; s < n; s++) {
    if (g[s] >= 0) continue;
    st.push_back({static_cast<int>(s), 0});
    on[s] = 1;
    while (!st.empty()) {
      auto& [v, k] = st.back();
      const auto& mv = moves[static_cast<std::size_t>(v)];
      if (k < mv.size()) {
        int to = mv[k++];
        if (g[static_cast<std::size_t>(to)] < 0) {
          assert(!on[static_cast<std::size_t>(to)] && "grundy: 閉路がある");
          on[static_cast<std::size_t>(to)] = 1;
          st.push_back({to, 0});
        }
        continue;
      }
      // 遷移先は全て確定済み
      for (int to : mv) {
        int x = g[static_cast<std::size_t>(to)];
        if (x < static_cast<int>(mark.size())) mark[static_cast<std::size_t>(x)] = stamp;
      }
      int m = 0;
      while (mark[static_cast<std::size_t>(m)] == stamp) m++;
      g[static_cast<std::size_t>(v)] = m;
      stamp++;
      on[static_cast<std::size_t>(v)] = 0;
      st.pop_back();
    }
  }
  return g;
}

/// 動けなければ負けのゲーム（閉路可）の各状態の勝ち 1・負け −1・引き分け 0 を返す。O(n + m)
inline std::vector<int> solve_game(const std::vector<std::vector<int>>& moves) {
  const std::size_t n = moves.size();
  std::vector<std::vector<int>> rev(n);
  std::vector<int> deg(n), res(n, 0), q;
  for (std::size_t v = 0; v < n; v++) {
    deg[v] = static_cast<int>(moves[v].size());
    for (int to : moves[v]) rev[static_cast<std::size_t>(to)].push_back(static_cast<int>(v));
    if (deg[v] == 0) res[v] = -1, q.push_back(static_cast<int>(v));
  }
  for (std::size_t h = 0; h < q.size(); h++) {
    int v = q[h];
    for (int u : rev[static_cast<std::size_t>(v)]) {
      std::size_t uu = static_cast<std::size_t>(u);
      if (res[uu] != 0) continue;
      if (res[static_cast<std::size_t>(v)] == -1) {
        res[uu] = 1;
        q.push_back(u);
      } else if (--deg[uu] == 0) {
        res[uu] = -1;
        q.push_back(u);
      }
    }
  }
  return res;
}

/// 通常 Nim で先手が勝つか。O(n)
template <typename T>
bool nim_first_wins(const std::vector<T>& piles) {
  T x = T();
  for (const T& p : piles) x ^= p;
  return x != T();
}

/// Misère Nim（最後に取ると負け）で先手が勝つか。O(n)
template <typename T>
bool misere_nim_first_wins(const std::vector<T>& piles) {
  bool big = false;
  T x = T();
  std::size_t ones = 0;
  for (const T& p : piles) {
    x ^= p;
    if (p > T(1)) big = true;
    if (p == T(1)) ones++;
  }
  if (!big) return ones % 2 == 0;
  return x != T();
}

/// 不偏ゲームの直和の Grundy 数（xor）を返す。O(n)
template <typename T>
T grundy_sum(const std::vector<T>& gs) {
  T x = T();
  for (const T& g : gs) x ^= g;
  return x;
}

/// {F(k) mod m, F(k+1) mod m} を返す。O(log k)
inline std::pair<std::uint64_t, std::uint64_t> fibonacci(std::uint64_t k, std::uint64_t m = 998244353) {
  assert(m >= 1);
  using U128 = unsigned __int128;
  auto mul = [&](std::uint64_t a, std::uint64_t b) { return static_cast<std::uint64_t>(U128(a) * b % m); };
  std::uint64_t a = 0, b = 1 % m;  // F(0), F(1)
  for (int i = 63; i >= 0; i--) {
    // (F(n), F(n+1)) → (F(2n), F(2n+1))
    std::uint64_t c = mul(a, static_cast<std::uint64_t>((2 * U128(b) + m - a) % m));  // F(2n) = F(n)(2F(n+1) - F(n))
    std::uint64_t d = static_cast<std::uint64_t>((U128(mul(a, a)) + mul(b, b)) % m);
    a = c, b = d;
    if ((k >> i) & 1) {
      std::uint64_t e = static_cast<std::uint64_t>((U128(a) + b) % m);
      a = b, b = e;
    }
  }
  return {a, b};
}

// 任意の環での等比数列和。one は環の乗法単位元（行列のように T(1) が無い型で渡す）
/// a + ar + … + ar^(k−1) を単位元 one を指定して返す（行列など）。O(log k) 回の乗算
template <typename T>
T geometric_sum_with_one(T a, T r, std::uint64_t k, T one) {
  // S(n) = 1 + r + … + r^(n-1)、P(n) = r^n を上位ビットから倍加
  // 途中で作る冪は和に現れる項 r^0..r^(k-1) だけ（使わない冪は作らない。整数の環で不要なあふれを起こさない）
  T s = one - one, p = one;
  for (int i = 63; i >= 0; i--) {
    const bool bit = (k >> i) & 1;
    // (S(n), P(n)) → (S(2n), P(2n)) = (S + P S, P P)。最後の段でビットが 0 なら P(2n) は使わない
    s = s + p * s;
    if (i || bit) p = p * p;
    if (bit) {
      s = s + p;         // S(n+1) = S(n) + r^n
      if (i) p = p * r;  // 最後の段の r^k は使わない
    }
  }
  return a * s;
}

// 環用の 3 引数版（T は乗法・加法と T(1) を持つ）。整数で使うと剰余は取らない
/// a + ar + … + ar^(k−1) を返す（modint など T(1) を持つ型）。O(log k) 回の乗算
template <typename T>
T geometric_sum(T a, T r, std::uint64_t k) {
  return geometric_sum_with_one(a, r, k, T(1));
}

// 整数 4 引数版：第 4 引数は常に法 m（1 <= m < 2^64）。a, r は負でもよく、mod m に直してから計算する。
// 引数の整数型は混在してよい（int、unsigned、long long、uint64_t など）。結果は 0..m-1
/// 整数で a + ar + … + ar^(k−1) mod m を返す（第 4 引数は法、負の a, r 可）。O(log k)
template <typename A, typename R, typename K, typename M,
          std::enable_if_t<std::is_integral_v<A> && std::is_integral_v<R> && std::is_integral_v<K> && std::is_integral_v<M>, int> = 0>
std::uint64_t geometric_sum(A a_, R r_, K k_, M m_) {
  if constexpr (std::is_signed_v<M>) assert(m_ >= 1);
  if constexpr (std::is_signed_v<K>) assert(k_ >= 0);
  const std::uint64_t m = static_cast<std::uint64_t>(m_), k = static_cast<std::uint64_t>(k_);
  assert(m >= 1);
  using U128 = unsigned __int128;
  auto norm = [&](auto x) -> std::uint64_t {
    if constexpr (std::is_signed_v<decltype(x)>) {
      if (x < 0) {
        // |x| mod m を引く（x = LLONG_MIN でもあふれないよう符号なしで）
        const std::uint64_t ax = static_cast<std::uint64_t>(-(static_cast<__int128>(x))) % m;
        return ax == 0 ? 0 : m - ax;
      }
    }
    return static_cast<std::uint64_t>(x) % m;
  };
  auto mul = [&](std::uint64_t x, std::uint64_t y) { return static_cast<std::uint64_t>(U128(x) * y % m); };
  auto add = [&](std::uint64_t x, std::uint64_t y) { return static_cast<std::uint64_t>((U128(x) + y) % m); };
  const std::uint64_t a = norm(a_), r = norm(r_);
  std::uint64_t s = 0, p = 1 % m;
  for (int i = 63; i >= 0; i--) {
    s = add(s, mul(p, s));
    p = mul(p, p);
    if ((k >> i) & 1) {
      s = add(s, p);
      p = mul(p, r);
    }
  }
  return mul(a, s);
}

/// 一次分数変換 x ↦ (ax + b) / (cx + d)
template <typename T = long long>
struct LinearFractional {
  /// 係数
  T a, b, c, d;
  // f(g(x))
  /// g の後に自分を適用する変換 f(g(x)) を返す。O(1)
  LinearFractional compose(const LinearFractional& g) const {
    return {a * g.a + b * g.c, a * g.b + b * g.d, c * g.a + d * g.c, c * g.b + d * g.d};
  }
};
// 初期値からの推論（C++17・C++20 共通）。int だけなら long long、double を含めば double
template <typename U>
LinearFractional(U, U, U, U) -> LinearFractional<default_coord_t<U>>;
template <typename A, typename B, typename C, typename D>
LinearFractional(A, B, C, D) -> LinearFractional<default_coord_t<A, B, C, D>>;

/// fs[0] を最初に適用する合成を返す。O(n)
template <typename T>
LinearFractional<T> compose_all(const std::vector<LinearFractional<T>>& fs) {
  LinearFractional<T> h{T(1), T(0), T(0), T(1)};
  for (const auto& f : fs) h = f.compose(h);
  return h;
}

/// p / q の連分数展開 [a0; a1, …] を返す。O(log min(p, q))
inline std::vector<long long> continued_fraction(long long p, long long q) {
  assert(p >= 0 && q >= 1);
  std::vector<long long> cf;
  while (q != 0) {
    cf.push_back(p / q);
    long long r = p % q;
    p = q, q = r;
  }
  return cf;
}

/// 連分数から近似分数 {p_k, q_k} の列を返す。O(長さ)
inline std::vector<std::pair<long long, long long>> convergents(const std::vector<long long>& cf) {
  std::vector<std::pair<long long, long long>> res;
  long long p0 = 1, q0 = 0, p1 = 0, q1 = 1;  // p_{-1}/q_{-1} = 1/0, p_{-2}/q_{-2} = 0/1
  for (long long a : cf) {
    long long p = a * p0 + p1, q = a * q0 + q1;
    res.push_back({p, q});
    p1 = p0, q1 = q0, p0 = p, q0 = q;
  }
  return res;
}

}  // namespace amentorimaru

// END cpp/include/math/game.hpp
