#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/combinatorics.hpp

// MOD-03 逆元の一括計算 / MOD-04 階乗・逆階乗・二項係数 / MOD-05 順列数・重複組合せ・多項係数
// MOD-06 巨大 n・小さい k の二項係数 / MOD-07 Lucas / MOD-08 合成数 mod の二項係数 / MOD-09 Catalan
// MOD-10 完全順列 / MOD-11 Stirling 数 / MOD-12 Bell 数 / MOD-13 分割数 / MOD-14 冪和 / MOD-15 包除原理
// MOD-16 Burnside の補題
// mint は modint.hpp の型（法は素数でなくてよいものは明記）。mint を省略すると modint998244353（固定法 998244353）。
// 例 Factorials f(10) は Factorials<modint998244353>、binom_large_n(10, 3) も同じ法。別の法は Factorials<modint1000000007> のように明示。
//
// - batch_inverse(a)  各 a[i] の逆元（すべて可逆）。O(n + log mod)
// - Factorials<mint> f(N)  N < 法（素数）。f.fact(n)、f.inv_fact(n)、f.inv(n)（n >= 1）、
//   f.C(n, k)、f.P(n, k)（n 個から k 個並べる）、f.H(n, k)（n 種から重複を許して k 個 = C(n+k-1, k)）、
//   f.multinomial(cnt)（Σcnt <= N）。範囲外の k（k < 0 または k > n）は 0。構築 O(N + log p)、各 O(1)
// - binom_large_n<mint>(n, k)  n は大きくてよく k < 法（素数）。O(k + log p)
// - Lucas lc(p)  小さい素数 p。lc(n, k) = C(n, k) mod p。構築 O(p)、質問 O(log_p n)
// - binom_table_mod(n, k, m = 998244353)  任意の法 m（合成数可）で C(n, k)。Pascal の三角形で O(n (k + 1))、空間 O(k + 1)
// - catalan<mint>(n)  C_0..C_n。素朴 DP O(n²)（法は任意）
// - derangements<mint>(n)  D_0..D_n（法は任意）。O(n)
// - stirling1<mint>(n, k) / stirling2<mint>(n, k)  符号なし第一種・第二種の表 [0..n][0..k]（法は任意）。O(n (k + 1))
// - bell<mint>(n)  B_0..B_n（法は任意）。O(n²)
// - partitions<mint>(n)  p(0)..p(n)（法は任意）。O(n²)
// - power_sum<mint>(N, k)  1^k + … + N^k（法は素数）。法 > k + 2 なら Lagrange 補間で O(k log k)、
//   法 <= k + 2 なら i^k の周期 p を使って O(p log k)
// - inclusion_exclusion<T = long long>(k, f)  f(mask) は mask の条件をすべて満たす個数。少なくとも 1 つ満たす個数。O(2^k 回評価)
// - burnside<T>(fixed)  fixed[g] は群の各元で固定される彩色数。同値類の数 = 平均。O(|G|)
//   T が整数なら割り切れること、mint なら |G| が可逆であること

#include <cassert>
#include <climits>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <vector>

#include "modint.hpp"

namespace amentorimaru {

/// 各要素の逆元をまとめて返す（すべて可逆）。O(n + log mod)
template <typename mint>
std::vector<mint> batch_inverse(const std::vector<mint>& a) {
  const std::size_t n = a.size();
  std::vector<mint> pre(n + 1, mint(1)), res(n);
  for (std::size_t i = 0; i < n; i++) pre[i + 1] = pre[i] * a[i];
  mint inv = pre[n].inv();
  for (std::size_t i = n; i-- > 0;) {
    res[i] = inv * pre[i];
    inv *= a[i];
  }
  return res;
}

/// 階乗・逆階乗の表と二項係数（N < 法、法は素数）
template <typename mint = modint998244353>
struct Factorials {
  std::vector<mint> f, fi;
  /// 0..N の表を作る。O(N + log p)
  explicit Factorials(int N) : f(static_cast<std::size_t>(N) + 1), fi(static_cast<std::size_t>(N) + 1) {
    assert(0 <= N && static_cast<long long>(N) < static_cast<long long>(mint::mod()));
    f[0] = 1;
    for (std::size_t i = 1; i < f.size(); i++) f[i] = f[i - 1] * mint(static_cast<long long>(i));
    fi.back() = f.back().inv();
    for (std::size_t i = f.size() - 1; i > 0; i--) fi[i - 1] = fi[i] * mint(static_cast<long long>(i));
  }
  /// 表の上限 N を返す。O(1)
  int max_n() const { return static_cast<int>(f.size()) - 1; }
  /// n! を返す。O(1)
  mint fact(int n) const {
    assert(0 <= n && n <= max_n());
    return f[static_cast<std::size_t>(n)];
  }
  /// 1 / n! を返す。O(1)
  mint inv_fact(int n) const {
    assert(0 <= n && n <= max_n());
    return fi[static_cast<std::size_t>(n)];
  }
  /// 1 / n（n >= 1）を返す。O(1)
  mint inv(int n) const {
    assert(1 <= n && n <= max_n());
    return fi[static_cast<std::size_t>(n)] * f[static_cast<std::size_t>(n - 1)];
  }
  /// 二項係数 C(n, k)（範囲外は 0）を返す。O(1)
  mint C(int n, int k) const {
    if (k < 0 || n < 0 || k > n) return mint(0);
    return fact(n) * inv_fact(k) * inv_fact(n - k);
  }
  /// 順列の数 P(n, k) を返す。O(1)
  mint P(int n, int k) const {
    if (k < 0 || n < 0 || k > n) return mint(0);
    return fact(n) * inv_fact(n - k);
  }
  /// 重複組合せ H(n, k) = C(n + k − 1, k) を返す。O(1)
  mint H(int n, int k) const {
    if (n == 0) return mint(k == 0 ? 1 : 0);
    return C(n + k - 1, k);
  }
  /// 多項係数 (Σcnt)! / Π cnt! を返す。O(|cnt|)
  mint multinomial(const std::vector<int>& cnt) const {
    int s = 0;
    mint r = 1;
    for (int c : cnt) {
      assert(c >= 0);
      s += c;
      r *= inv_fact(c);
    }
    return r * fact(s);
  }
};

/// n が大きく k が小さい C(n, k) を返す。O(k + log p)
template <typename mint = modint998244353>
mint binom_large_n(long long n, long long k) {
  if (k < 0 || n < 0 || k > n) return mint(0);
  assert(k < static_cast<long long>(mint::mod()));
  mint num = 1, den = 1;
  for (long long i = 0; i < k; i++) num *= mint(n - i), den *= mint(i + 1);
  return num / den;
}

/// 小さい素数 p を法とする二項係数（Lucas の定理）
struct Lucas {
  int p;
  std::vector<std::vector<int>> c;  // c[n][k]（n, k < p）
  /// 素数 p の表を作る。O(p²)
  explicit Lucas(int p_) : p(p_), c(static_cast<std::size_t>(p_), std::vector<int>(static_cast<std::size_t>(p_), 0)) {
    assert(2 <= p && p <= 5000);
    for (int n = 0; n < p; n++) {
      c[static_cast<std::size_t>(n)][0] = 1;
      for (int k = 1; k <= n; k++)
        c[static_cast<std::size_t>(n)][static_cast<std::size_t>(k)] =
            (c[static_cast<std::size_t>(n - 1)][static_cast<std::size_t>(k - 1)] + (k < n ? c[static_cast<std::size_t>(n - 1)][static_cast<std::size_t>(k)] : 0)) % p;
    }
  }
  /// C(n, k) mod p を返す。O(log_p n)
  int operator()(long long n, long long k) const {
    if (k < 0 || n < 0 || k > n) return 0;
    long long r = 1;
    while (n || k) {
      auto a = static_cast<std::size_t>(n % p), b = static_cast<std::size_t>(k % p);
      if (b > a) return 0;
      r = r * c[a][b] % p;
      n /= p, k /= p;
    }
    return static_cast<int>(r);
  }
};

/// 任意の法 m（合成数可）で C(n, k) を返す。O(n(k + 1))
inline long long binom_table_mod(int n, int k, long long m = 998244353) {
  assert(m >= 1);
  if (k < 0 || n < 0 || k > n) return 0;
  std::vector<long long> row(static_cast<std::size_t>(k) + 1, 0);
  row[0] = 1 % m;
  for (int i = 1; i <= n; i++)
    for (int j = std::min(i, k); j >= 1; j--) row[static_cast<std::size_t>(j)] = (row[static_cast<std::size_t>(j)] + row[static_cast<std::size_t>(j - 1)]) % m;
  return row[static_cast<std::size_t>(k)];
}

/// Catalan 数 C_0..C_n を返す（法は任意）。O(n²)
template <typename mint = modint998244353>
std::vector<mint> catalan(int n) {
  std::vector<mint> c(static_cast<std::size_t>(n) + 1, mint(0));
  c[0] = 1;
  for (std::size_t i = 1; i < c.size(); i++)
    for (std::size_t j = 0; j < i; j++) c[i] += c[j] * c[i - 1 - j];
  return c;
}

/// 完全順列の数 D_0..D_n を返す（法は任意）。O(n)
template <typename mint = modint998244353>
std::vector<mint> derangements(int n) {
  std::vector<mint> d(static_cast<std::size_t>(n) + 1, mint(0));
  d[0] = 1;
  for (std::size_t i = 2; i < d.size(); i++) d[i] = mint(static_cast<long long>(i - 1)) * (d[i - 1] + d[i - 2]);
  return d;
}

/// 符号なし第一種 Stirling 数の表 [0..n][0..k] を返す。O(n(k + 1))
template <typename mint = modint998244353>
std::vector<std::vector<mint>> stirling1(int n, int k) {
  std::vector<std::vector<mint>> s(static_cast<std::size_t>(n) + 1, std::vector<mint>(static_cast<std::size_t>(k) + 1, mint(0)));
  s[0][0] = 1;
  for (std::size_t i = 1; i < s.size(); i++)
    for (std::size_t j = 1; j < s[i].size(); j++) s[i][j] = s[i - 1][j - 1] + mint(static_cast<long long>(i - 1)) * s[i - 1][j];
  return s;
}

/// 第二種 Stirling 数の表 [0..n][0..k] を返す。O(n(k + 1))
template <typename mint = modint998244353>
std::vector<std::vector<mint>> stirling2(int n, int k) {
  std::vector<std::vector<mint>> s(static_cast<std::size_t>(n) + 1, std::vector<mint>(static_cast<std::size_t>(k) + 1, mint(0)));
  s[0][0] = 1;
  for (std::size_t i = 1; i < s.size(); i++)
    for (std::size_t j = 1; j < s[i].size(); j++) s[i][j] = s[i - 1][j - 1] + mint(static_cast<long long>(j)) * s[i - 1][j];
  return s;
}

/// Bell 数 B_0..B_n を返す（法は任意）。O(n²)
template <typename mint = modint998244353>
std::vector<mint> bell(int n) {
  auto s = stirling2<mint>(n, n);
  std::vector<mint> b(static_cast<std::size_t>(n) + 1, mint(0));
  for (std::size_t i = 0; i < b.size(); i++)
    for (std::size_t j = 0; j <= i; j++) b[i] += s[i][j];
  return b;
}

/// 分割数 p(0)..p(n) を返す（法は任意）。O(n²)
template <typename mint = modint998244353>
std::vector<mint> partitions(int n) {
  std::vector<mint> p(static_cast<std::size_t>(n) + 1, mint(0));
  p[0] = 1;
  for (std::size_t part = 1; part < p.size(); part++)
    for (std::size_t s = part; s < p.size(); s++) p[s] += p[s - part];
  return p;
}

/// 1^k + … + N^k を返す（法は素数）。O(k log k)（法が小さいと O(p log k)）
template <typename mint = modint998244353>
mint power_sum(long long N, int k) {
  assert(N >= 0 && k >= 0);
  const long long p = static_cast<long long>(mint::mod());
  // 分岐の判定は広い型で（k が INT_MAX 付近でも k + 2 があふれない）
  if (p <= static_cast<long long>(k) + 2) {
    // 法が小さい（p <= k + 2）と補間に必要な階乗の逆元が無い。i^k mod p は i について周期 p なので
    // Σ_{i=1}^{N} = (N / p)·S(p) + S(N mod p)、S(r) = Σ_{i=1}^{r} i^k を直接足す。O(p log k)
    auto S = [&](long long r) {
      mint s = 0;
      for (long long i = 1; i <= r; i++) s += mint(i).pow(static_cast<std::uint64_t>(k));
      return s;
    };
    return mint(N / p) * S(p) + S(N % p);
  }
  // f(x) = Σ_{i=1}^{x} i^k は k+1 次多項式。x = 0..k+1 の値から Lagrange 補間（p > k + 2 なので逆元がある）。
  // ここでは k + 2 < p < 2^32 だが、長さ m は int で作るので int に収まる範囲に限る
  assert(k <= INT_MAX - 2);
  const int m = k + 2;
  std::vector<mint> y(static_cast<std::size_t>(m), mint(0));
  for (int x = 1; x < m; x++) y[static_cast<std::size_t>(x)] = y[static_cast<std::size_t>(x - 1)] + mint(x).pow(static_cast<std::uint64_t>(k));
  if (N < m) return y[static_cast<std::size_t>(N)];
  mint t = mint(N);
  std::vector<mint> pre(static_cast<std::size_t>(m) + 1, mint(1)), suf(static_cast<std::size_t>(m) + 1, mint(1));
  for (int i = 0; i < m; i++) pre[static_cast<std::size_t>(i + 1)] = pre[static_cast<std::size_t>(i)] * (t - mint(i));
  for (int i = m - 1; i >= 0; i--) suf[static_cast<std::size_t>(i)] = suf[static_cast<std::size_t>(i + 1)] * (t - mint(i));
  Factorials<mint> f(m);
  mint res = 0;
  for (int i = 0; i < m; i++) {
    mint term = y[static_cast<std::size_t>(i)] * pre[static_cast<std::size_t>(i)] * suf[static_cast<std::size_t>(i + 1)] * f.inv_fact(i) * f.inv_fact(m - 1 - i);
    res += (m - 1 - i) % 2 ? -term : term;
  }
  return res;
}

/// f(mask)（mask の条件をすべて満たす個数）から、少なくとも 1 つ満たす個数を包除原理で返す。O(2^k 回の評価)
template <typename T = long long, typename F>
T inclusion_exclusion(int k, F f) {
  assert(0 <= k && k < 63);
  T res = T(0);
  for (std::uint64_t mask = 1; mask < (std::uint64_t{1} << k); mask++) {
    T v = f(mask);
    if (__builtin_popcountll(mask) % 2) {
      res += v;
    } else {
      res -= v;
    }
  }
  return res;
}

/// 各群元で固定される数の平均（Burnside の補題で同値類の数）を返す。O(|G|)
template <typename T>
T burnside(const std::vector<T>& fixed) {
  assert(!fixed.empty());
  T s = T(0);
  for (const T& x : fixed) s += x;
  if constexpr (std::is_integral<T>::value) {
    assert(s % static_cast<T>(fixed.size()) == 0);
    return s / static_cast<T>(fixed.size());
  } else {
    return s / T(static_cast<long long>(fixed.size()));
  }
}

}  // namespace amentorimaru
// END cpp/include/math/combinatorics.hpp
