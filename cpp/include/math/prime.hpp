#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/prime.hpp

// PRIME-01 素数列挙 / PRIME-02 最小素因数表 / PRIME-03 区間篩 / PRIME-04 試し割り / PRIME-05 約数列挙
// PRIME-06 Euler φ / PRIME-07 Möbius / PRIME-08 約数個数・約数和テーブル / PRIME-09 素数計数
// PRIME-10 乗法的関数の総和 / PRIME-11 互いに素な整数の個数
//
// - primes_up_to(n)  n 以下の素数（エラトステネス）。O(n log log n)
// - LinearSieve s(n)  線形篩。s.spf[x]（最小素因数、spf[0] = spf[1] = 0）、s.primes、s.phi[x]、s.mu[x]、
//   s.factorize(x) は x <= n の素因数分解 {素数, 指数}（昇順）。構築 O(n)、分解 O(log x)
// - segment_sieve(L, R)  閉区間 [L, R] の素数（0 <= L <= R）。O(√R + (R - L + 1) log log R)
// - factorize(x)  試し割りによる素因数分解（x >= 1）。O(√x)
// - divisors(x)  正の約数を昇順に。O(√x)
// - divisor_tables(n)  {個数, 和} の表（0..n、0 番目は 0）。O(n log n)
// - PrimeCounter pc(n)  pc(x) は x 以下の素数の個数（x <= n）。篩と累積和で O(n log log n) → O(1)
//   prime_pi(n)  大きい n（10^11 程度まで）の π(n)。O(n^{3/4} / log n)
// - multiplicative_sum<T>(n, f)  f(p, e, p^e) で素数冪の値を与えた乗法的関数の 1..n の和（f(1) = 1）。O(n)
// - coprime_count(x, N)  1..N のうち x と互いに素な個数（x >= 1、N >= 0）。O(√x + 2^k)
// 型の既定: multiplicative_sum の T を省略すると long long。

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include "integer.hpp"

namespace amentorimaru {

/// n 以下の素数を返す。O(n log log n)
inline std::vector<int> primes_up_to(int n) {
  std::vector<int> ps;
  if (n < 2) return ps;
  std::vector<char> comp(static_cast<std::size_t>(n) + 1, 0);
  for (long long i = 2; i <= n; i++) {
    if (comp[static_cast<std::size_t>(i)]) continue;
    ps.push_back(static_cast<int>(i));
    for (long long j = i * i; j <= n; j += i) comp[static_cast<std::size_t>(j)] = 1;
  }
  return ps;
}

/// 線形篩（最小素因数・素数・φ・μ の表）
struct LinearSieve {
  int n;
  /// 最小素因数 spf、素数の列 primes、Euler の φ、Möbius の μ の表
  std::vector<int> spf, primes, phi, mu;
  /// 0..n の表を作る。O(n)
  explicit LinearSieve(int n_) : n(n_) {
    assert(n >= 0);
    const std::size_t N = static_cast<std::size_t>(n) + 1;
    spf.assign(N, 0), phi.assign(N, 0), mu.assign(N, 0);
    if (n >= 1) phi[1] = 1, mu[1] = 1;
    for (int i = 2; i <= n; i++) {
      auto I = static_cast<std::size_t>(i);
      if (spf[I] == 0) spf[I] = i, primes.push_back(i), phi[I] = i - 1, mu[I] = -1;
      for (int p : primes) {
        long long ip = 1LL * i * p;
        if (p > spf[I] || ip > n) break;
        auto IP = static_cast<std::size_t>(ip);
        spf[IP] = p;
        if (p == spf[I]) {
          phi[IP] = phi[I] * p;
          mu[IP] = 0;
        } else {
          phi[IP] = phi[I] * (p - 1);
          mu[IP] = -mu[I];
        }
      }
    }
  }
  /// x <= n を {素数, 指数} の昇順に素因数分解する。O(log x)
  std::vector<std::pair<int, int>> factorize(int x) const {
    assert(1 <= x && x <= n);
    std::vector<std::pair<int, int>> f;
    while (x > 1) {
      int p = spf[static_cast<std::size_t>(x)], e = 0;
      while (x % p == 0) x /= p, e++;
      f.emplace_back(p, e);
    }
    return f;
  }
};

/// 閉区間 [L, R] の素数を返す。O(√R + (R − L) log log R)
inline std::vector<long long> segment_sieve(long long L, long long R) {
  assert(0 <= L && L <= R);
  const long long r = static_cast<long long>(isqrt(static_cast<u64>(R)));
  std::vector<char> is(static_cast<std::size_t>(R - L + 1), 1);
  for (long long x = L; x <= std::min(R, 1LL); x++) is[static_cast<std::size_t>(x - L)] = 0;
  for (int p : primes_up_to(static_cast<int>(r))) {
    long long start = std::max(1LL * p * p, (L + p - 1) / p * p);
    for (long long j = start; j <= R; j += p) is[static_cast<std::size_t>(j - L)] = 0;
  }
  std::vector<long long> res;
  for (long long x = L; x <= R; x++)
    if (is[static_cast<std::size_t>(x - L)]) res.push_back(x);
  return res;
}

/// x を試し割りで素因数分解する。O(√x)
inline std::vector<std::pair<u64, int>> factorize(u64 x) {
  assert(x >= 1);
  std::vector<std::pair<u64, int>> f;
  for (u64 p = 2; p <= x / p; p += (p == 2 ? 1 : 2)) {
    if (x % p) continue;
    int e = 0;
    while (x % p == 0) x /= p, e++;
    f.emplace_back(p, e);
  }
  if (x > 1) f.emplace_back(x, 1);
  return f;
}

/// x の正の約数を昇順に返す。O(√x)
inline std::vector<u64> divisors(u64 x) {
  assert(x >= 1);
  std::vector<u64> lo, hi;
  for (u64 d = 1; d <= x / d; d++) {
    if (x % d) continue;
    lo.push_back(d);
    if (d != x / d) hi.push_back(x / d);
  }
  lo.insert(lo.end(), hi.rbegin(), hi.rend());
  return lo;
}

/// 0..n の約数の {個数, 和} の表を返す。O(n log n)
inline std::pair<std::vector<int>, std::vector<long long>> divisor_tables(int n) {
  assert(n >= 0);
  std::vector<int> cnt(static_cast<std::size_t>(n) + 1, 0);
  std::vector<long long> sum(static_cast<std::size_t>(n) + 1, 0);
  for (int d = 1; d <= n; d++)
    for (int m = d; m <= n; m += d) cnt[static_cast<std::size_t>(m)]++, sum[static_cast<std::size_t>(m)] += d;
  return {cnt, sum};
}

/// x 以下の素数の個数（x <= n）を表で答える
struct PrimeCounter {
  std::vector<int> pi;
  /// 0..n の表を作る。O(n log log n)
  explicit PrimeCounter(int n) : pi(static_cast<std::size_t>(std::max(n, 0)) + 1, 0) {
    for (int p : primes_up_to(n)) pi[static_cast<std::size_t>(p)] = 1;
    for (std::size_t i = 1; i < pi.size(); i++) pi[i] += pi[i - 1];
  }
  /// x 以下の素数の個数を返す。O(1)
  int operator()(int x) const {
    assert(0 <= x && static_cast<std::size_t>(x) < pi.size());
    return pi[static_cast<std::size_t>(x)];
  }
};

// Lucy の方法。v = n / i の形の値すべてについて「v 以下で、使った素数で消えない数」を数える
/// n 以下の素数の個数 π(n) を返す（10^11 程度まで）。O(n^(3/4) / log n)
inline long long prime_pi(long long n) {
  if (n < 2) return 0;
  const long long r = static_cast<long long>(isqrt(static_cast<u64>(n)));
  std::vector<long long> small(static_cast<std::size_t>(r) + 1), large(static_cast<std::size_t>(r) + 1);
  // small[v] は値 v、large[i] は値 n / i の個数（1 を除く）
  for (long long v = 1; v <= r; v++) small[static_cast<std::size_t>(v)] = v - 1;
  for (long long i = 1; i <= r; i++) large[static_cast<std::size_t>(i)] = n / i - 1;
  for (long long p = 2; p <= r; p++) {
    if (small[static_cast<std::size_t>(p)] == small[static_cast<std::size_t>(p - 1)]) continue;  // p は合成数
    const long long sp = small[static_cast<std::size_t>(p - 1)], p2 = p * p;
    const long long lim = std::min(r, n / p2);
    for (long long i = 1; i <= lim; i++) {
      long long d = i * p;
      long long cnt = d <= r ? large[static_cast<std::size_t>(d)] : small[static_cast<std::size_t>(n / d)];
      large[static_cast<std::size_t>(i)] -= cnt - sp;
    }
    for (long long v = r; v >= p2; v--) small[static_cast<std::size_t>(v)] -= small[static_cast<std::size_t>(v / p)] - sp;
  }
  return large[1];
}

/// 素数冪での値 f(p, e, p^e) で決まる乗法的関数の 1..n の和を返す。O(n)
template <typename T = long long, typename F>
T multiplicative_sum(int n, F f) {
  if (n < 1) return T(0);
  const std::size_t N = static_cast<std::size_t>(n) + 1;
  std::vector<T> val(N, T(0));
  std::vector<int> spf(N, 0), pk(N, 0), ex(N, 0), primes;  // pk[x] は x の最小素因数の冪部分、ex はその指数
  val[1] = T(1);
  T sum = T(1);
  for (int i = 2; i <= n; i++) {
    auto I = static_cast<std::size_t>(i);
    if (spf[I] == 0) {
      spf[I] = i, pk[I] = i, ex[I] = 1, primes.push_back(i);
      val[I] = f(i, 1, static_cast<long long>(i));
    }
    sum += val[I];
    for (int p : primes) {
      long long ip = 1LL * i * p;
      if (p > spf[I] || ip > n) break;
      auto IP = static_cast<std::size_t>(ip);
      spf[IP] = p;
      if (p == spf[I]) {
        pk[IP] = pk[I] * p, ex[IP] = ex[I] + 1;
        int rest = static_cast<int>(ip / pk[IP]);
        T pe = f(p, ex[IP], static_cast<long long>(pk[IP]));
        val[IP] = rest == 1 ? pe : val[static_cast<std::size_t>(rest)] * pe;
      } else {
        pk[IP] = p, ex[IP] = 1;
        val[IP] = val[I] * val[static_cast<std::size_t>(p)];
      }
    }
  }
  return sum;
}

/// 1..N のうち x と互いに素な個数を返す。O(√x + 2^k)
inline long long coprime_count(u64 x, long long N) {
  assert(x >= 1 && N >= 0);
  std::vector<long long> ps;
  for (auto [p, e] : factorize(x)) ps.push_back(static_cast<long long>(p));
  long long res = 0;
  const std::size_t k = ps.size();
  for (std::size_t mask = 0; mask < (std::size_t{1} << k); mask++) {
    long long d = 1;
    int bits = 0;
    for (std::size_t i = 0; i < k; i++)
      if (mask >> i & 1) {
        bits++;
        if (d > N / ps[i]) { d = N + 1; } else { d *= ps[i]; }
      }
    long long c = d > N ? 0 : N / d;
    res += bits % 2 ? -c : c;
  }
  return res;
}

}  // namespace amentorimaru
// END cpp/include/math/prime.hpp
