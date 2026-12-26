#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/set_function.hpp

// CONV-07 部分集合・上位集合ゼータ変換と逆変換 / CONV-08 AND・OR 畳み込み / CONV-09 XOR 畳み込み
// CONV-10 部分集合畳み込み / CONV-11 約数・倍数ゼータ変換と逆変換 / CONV-12 gcd・lcm 畳み込み
// 集合関数は長さ 2^k の列（添字がビット集合）。T は + - * を持つ型（整数か modint など）。
//
// - subset_zeta(a)  b[S] = Σ_{T ⊆ S} a[T]。subset_mobius は逆。superset_zeta(a)・superset_mobius(a) は T ⊇ S。O(k 2^k)
// - or_convolution(a, b)  c[S] = Σ_{T ∪ U = S} a[T] b[U]。and_convolution は T ∩ U = S。O(k 2^k)
// - walsh_hadamard(a, inverse)  逆変換は 2^k で割る（整数なら割り切れる前提、modint なら逆元）。
//   xor_convolution(a, b)  c[S] = Σ_{T ^ U = S} a[T] b[U]。O(k 2^k)
// - subset_convolution(a, b)  c[S] = Σ_{T ⊆ S} a[T] b[S \ T]。ランク付きゼータ変換で O(k² 2^k)
// - 約数・倍数（添字 1..n、a[0] は無視して 0 を返す）
//   divisor_zeta(a)  b[n] = Σ_{d | n} a[d]、divisor_mobius は逆。
//   multiple_zeta(a)  b[d] = Σ_{d | n} a[n]、multiple_mobius は逆。素数ごとの走査で O(n log log n)
// - gcd_convolution(a, b)  c[k] = Σ_{gcd(i, j) = k} a[i] b[j]（1 <= i, j <= n）。
//   lcm_convolution(a, b)  c[k] = Σ_{lcm(i, j) = k} a[i] b[j]（k <= n のみ）。O(n log log n)

#include <cassert>
#include <cstddef>
#include <type_traits>
#include <vector>

namespace amentorimaru {

namespace setfn_detail {
inline std::size_t check_pow2(std::size_t n) {
  assert(n > 0 && (n & (n - 1)) == 0);
  return n;
}
inline std::vector<int> primes_upto(int n) {
  std::vector<char> comp(static_cast<std::size_t>(n) + 1, 0);
  std::vector<int> ps;
  for (int i = 2; i <= n; i++) {
    if (comp[static_cast<std::size_t>(i)]) continue;
    ps.push_back(i);
    for (long long j = 1LL * i * i; j <= n; j += i) comp[static_cast<std::size_t>(j)] = 1;
  }
  return ps;
}
}  // namespace setfn_detail

/// b[S] = Σ_{T ⊆ S} a[T] を返す。O(k 2^k)
template <typename T>
std::vector<T> subset_zeta(std::vector<T> a) {
  const std::size_t n = setfn_detail::check_pow2(a.size());
  for (std::size_t w = 1; w < n; w <<= 1)
    for (std::size_t s = 0; s < n; s++)
      if (s & w) a[s] += a[s ^ w];
  return a;
}
/// subset_zeta の逆変換を返す。O(k 2^k)
template <typename T>
std::vector<T> subset_mobius(std::vector<T> a) {
  const std::size_t n = setfn_detail::check_pow2(a.size());
  for (std::size_t w = 1; w < n; w <<= 1)
    for (std::size_t s = 0; s < n; s++)
      if (s & w) a[s] -= a[s ^ w];
  return a;
}
/// b[S] = Σ_{T ⊇ S} a[T] を返す。O(k 2^k)
template <typename T>
std::vector<T> superset_zeta(std::vector<T> a) {
  const std::size_t n = setfn_detail::check_pow2(a.size());
  for (std::size_t w = 1; w < n; w <<= 1)
    for (std::size_t s = 0; s < n; s++)
      if (!(s & w)) a[s] += a[s | w];
  return a;
}
/// superset_zeta の逆変換を返す。O(k 2^k)
template <typename T>
std::vector<T> superset_mobius(std::vector<T> a) {
  const std::size_t n = setfn_detail::check_pow2(a.size());
  for (std::size_t w = 1; w < n; w <<= 1)
    for (std::size_t s = 0; s < n; s++)
      if (!(s & w)) a[s] -= a[s | w];
  return a;
}

/// c[S] = Σ_{T ∪ U = S} a[T] b[U] を返す。O(k 2^k)
template <typename T>
std::vector<T> or_convolution(const std::vector<T>& a, const std::vector<T>& b) {
  assert(a.size() == b.size());
  auto x = subset_zeta(a), y = subset_zeta(b);
  for (std::size_t i = 0; i < x.size(); i++) x[i] *= y[i];
  return subset_mobius(x);
}
/// c[S] = Σ_{T ∩ U = S} a[T] b[U] を返す。O(k 2^k)
template <typename T>
std::vector<T> and_convolution(const std::vector<T>& a, const std::vector<T>& b) {
  assert(a.size() == b.size());
  auto x = superset_zeta(a), y = superset_zeta(b);
  for (std::size_t i = 0; i < x.size(); i++) x[i] *= y[i];
  return superset_mobius(x);
}

/// Walsh–Hadamard 変換を返す（inverse なら 2^k で割る）。O(k 2^k)
template <typename T>
std::vector<T> walsh_hadamard(std::vector<T> a, bool inverse) {
  const std::size_t n = setfn_detail::check_pow2(a.size());
  for (std::size_t w = 1; w < n; w <<= 1)
    for (std::size_t s = 0; s < n; s++)
      if (!(s & w)) {
        T x = a[s], y = a[s | w];
        a[s] = x + y, a[s | w] = x - y;
      }
  if (inverse) {
    if constexpr (std::is_integral_v<T>) {
      for (auto& x : a) x /= static_cast<T>(n);
    } else {
      T inv = T(1) / T(static_cast<long long>(n));
      for (auto& x : a) x *= inv;
    }
  }
  return a;
}
/// c[S] = Σ_{T ^ U = S} a[T] b[U] を返す。O(k 2^k)
template <typename T>
std::vector<T> xor_convolution(const std::vector<T>& a, const std::vector<T>& b) {
  assert(a.size() == b.size());
  auto x = walsh_hadamard(a, false), y = walsh_hadamard(b, false);
  for (std::size_t i = 0; i < x.size(); i++) x[i] *= y[i];
  return walsh_hadamard(x, true);
}

/// c[S] = Σ_{T ⊆ S} a[T] b[S \ T] を返す。O(k² 2^k)
template <typename T>
std::vector<T> subset_convolution(const std::vector<T>& a, const std::vector<T>& b) {
  assert(a.size() == b.size());
  const std::size_t n = setfn_detail::check_pow2(a.size());
  int k = 0;
  while ((std::size_t(1) << k) < n) k++;
  const std::size_t K = static_cast<std::size_t>(k) + 1;
  // ra[s][r]: |T| = r の項
  std::vector<std::vector<T>> ra(n, std::vector<T>(K, T())), rb(n, std::vector<T>(K, T()));
  for (std::size_t s = 0; s < n; s++) {
    std::size_t pc = static_cast<std::size_t>(__builtin_popcountll(s));
    ra[s][pc] = a[s], rb[s][pc] = b[s];
  }
  for (std::size_t w = 1; w < n; w <<= 1)
    for (std::size_t s = 0; s < n; s++)
      if (s & w)
        for (std::size_t r = 0; r < K; r++) ra[s][r] += ra[s ^ w][r], rb[s][r] += rb[s ^ w][r];
  for (std::size_t s = 0; s < n; s++) {
    std::vector<T> c(K, T());
    for (std::size_t i = 0; i < K; i++)
      for (std::size_t j = 0; i + j < K; j++) c[i + j] += ra[s][i] * rb[s][j];
    ra[s] = c;
  }
  for (std::size_t w = 1; w < n; w <<= 1)
    for (std::size_t s = 0; s < n; s++)
      if (s & w)
        for (std::size_t r = 0; r < K; r++) ra[s][r] -= ra[s ^ w][r];
  std::vector<T> res(n);
  for (std::size_t s = 0; s < n; s++) res[s] = ra[s][static_cast<std::size_t>(__builtin_popcountll(s))];
  return res;
}

/// b[n] = Σ_{d | n} a[d] を返す。O(n log log n)
template <typename T>
std::vector<T> divisor_zeta(std::vector<T> a) {
  const int n = static_cast<int>(a.size()) - 1;
  if (n >= 0) a[0] = T();
  for (int p : setfn_detail::primes_upto(n))
    for (int i = 1; 1LL * i * p <= n; i++) a[static_cast<std::size_t>(i * p)] += a[static_cast<std::size_t>(i)];
  return a;
}
/// divisor_zeta の逆変換を返す。O(n log log n)
template <typename T>
std::vector<T> divisor_mobius(std::vector<T> a) {
  const int n = static_cast<int>(a.size()) - 1;
  if (n >= 0) a[0] = T();
  for (int p : setfn_detail::primes_upto(n))
    for (int i = n / p; i >= 1; i--) a[static_cast<std::size_t>(i * p)] -= a[static_cast<std::size_t>(i)];
  return a;
}
/// b[d] = Σ_{d | n} a[n] を返す。O(n log log n)
template <typename T>
std::vector<T> multiple_zeta(std::vector<T> a) {
  const int n = static_cast<int>(a.size()) - 1;
  if (n >= 0) a[0] = T();
  for (int p : setfn_detail::primes_upto(n))
    for (int i = n / p; i >= 1; i--) a[static_cast<std::size_t>(i)] += a[static_cast<std::size_t>(i * p)];
  return a;
}
/// multiple_zeta の逆変換を返す。O(n log log n)
template <typename T>
std::vector<T> multiple_mobius(std::vector<T> a) {
  const int n = static_cast<int>(a.size()) - 1;
  if (n >= 0) a[0] = T();
  for (int p : setfn_detail::primes_upto(n))
    for (int i = 1; 1LL * i * p <= n; i++) a[static_cast<std::size_t>(i)] -= a[static_cast<std::size_t>(i * p)];
  return a;
}

/// c[k] = Σ_{gcd(i, j) = k} a[i] b[j] を返す。O(n log log n)
template <typename T>
std::vector<T> gcd_convolution(const std::vector<T>& a, const std::vector<T>& b) {
  assert(a.size() == b.size());
  auto x = multiple_zeta(a), y = multiple_zeta(b);
  for (std::size_t i = 0; i < x.size(); i++) x[i] *= y[i];
  return multiple_mobius(x);
}
/// c[k] = Σ_{lcm(i, j) = k} a[i] b[j]（k <= n）を返す。O(n log log n)
template <typename T>
std::vector<T> lcm_convolution(const std::vector<T>& a, const std::vector<T>& b) {
  assert(a.size() == b.size());
  auto x = divisor_zeta(a), y = divisor_zeta(b);
  for (std::size_t i = 0; i < x.size(); i++) x[i] *= y[i];
  return divisor_mobius(x);
}

}  // namespace amentorimaru

// END cpp/include/math/set_function.hpp
