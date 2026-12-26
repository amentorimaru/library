#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/fps.hpp

// FPS-01 多項式の四則演算と剰余 / FPS-02 微分・積分 / FPS-03 逆数 / FPS-04 log・exp / FPS-05 整数乗
// FPS-06 平方根 / FPS-07 合成 / FPS-08 合成逆元 / FPS-09 Taylor shift / FPS-10 多点評価 / FPS-11 補間
// FPS-12 等間隔 Lagrange 補間 / FPS-13 有限差分 / FPS-14 Kitamasa 法 / FPS-15 Bostan-Mori 法
// FPS-16 Berlekamp-Massey 法
// 多項式・形式的冪級数は std::vector<T>（添字が次数）。T は体（modint など）。
// 積は poly_mul：modint で、法が素数かつ必要な変換長 L が P − 1 を割るなら直接 NTT（静的・動的とも。動的な法を変えると
// 根の表を作り直す）、それ以外の modint は convolution_mod（登録した 12 法なら単一法、他は 3 素数 CRT）、modint 以外は素朴法。
// 以下 M(n) は長さ n の積の費用。
//
// - poly_add / poly_sub / poly_mul、poly_divmod(a, b)（{商, 余り}、b の最高次は非零）、poly_div、poly_mod。
//   divmod は逆数を使って O(M(n))（短いときは筆算）。結果の末尾の 0 は落とす（余りが 0 なら空）
// - fps_derivative(f)、fps_integral(f)（定数項 0、1..n が可逆）。O(n)
// - fps_inv(f, n)  f[0] 可逆。先頭 n 項。Newton 法で O(M(n))
// - fps_log(f, n)  f[0] = 1。fps_exp(f, n)  f[0] = 0。1..n が可逆であること。O(M(n))
//   NTT が使える modint（長さ 2^⌈log n⌉+1 の変換に対応）では、逆数は上半分だけを計算する更新（1 段で長さ 2m の変換 5 回）、
//   log はその逆数と線形時間の逆元表、exp は逆数を持ち回って log を作り直さない方法を使う。
//   modint998244353 で定数項以外の非零項が 10 個以下なら、係数を漸化式で直接決める（O(n K)）。
//   それ以外（double、NTT 非対応の法など）は poly_mul による汎用の Newton 法
// - fps_pow(f, k, n)  f^k の先頭 n 項（k は非負整数、f の先頭の 0 も扱う）。O(M(n))
// - fps_sqrt(f, n, s0)  f[0] ≠ 0 で s0² = f[0] となる s0 を渡す。2 が可逆。O(M(n))
// - fps_compose(f, g, n)  f(g(x)) の先頭 n 項（g[0] = 0）。Horner 法で O(n M(n))
// - fps_compositional_inverse(f, n)  f[0] = 0、f[1] 可逆。f(g(x)) = x の g の先頭 n 項。Lagrange 反転で O(n M(n))
// - taylor_shift(f, c)  f(x + c) の係数。O(n²)
// - multipoint_eval(f, xs)  各 xs[i] での値。部分積木と高速剰余で O(M(n) log n)
// - interpolate(xs, ys)  相異なる xs を通る次数 n 未満の多項式。Newton 補間で O(n²)
// - lagrange_equally_spaced(ys, x)  f(0) = ys[0], …, f(n-1) = ys[n-1] の補間多項式の f(x)。
//   1..n-1 が可逆であること。O(n + log mod)
// - finite_differences(ys)  d[0] = ys、d[k][i] = d[k-1][i+1] - d[k-1][i] の表。O(n²)
// - 線形漸化式は a[i] = c[0] a[i-1] + c[1] a[i-2] + … + c[k-1] a[i-k] の形で表す
//   kitamasa(c, a, n)  初期値 a[0..k-1] から a[n]。O(k² log n)
//   bostan_mori(P, Q, n)  [x^n] P(x) / Q(x)（Q[0] 可逆）。O(M(k) log n)
//   berlekamp_massey(s)  s に合う最短の c（長さ k）。O(n²)

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <utility>
#include <vector>

#include "convolution.hpp"
#include "modint.hpp"

namespace amentorimaru {

namespace fps_detail {
template <typename T>
constexpr bool is_modint_v = std::is_base_of_v<ModIntBase<T>, T>;
template <typename T>
void trim(std::vector<T>& a) {
  while (!a.empty() && a.back() == T()) a.pop_back();
}
template <typename T>
std::vector<T> prefix(const std::vector<T>& a, std::size_t n) {
  std::vector<T> r(a.begin(), a.begin() + static_cast<long>(std::min(n, a.size())));
  r.resize(n, T());
  return r;
}
}  // namespace fps_detail

// 前方宣言（定義は下。NTT が使える modint は高速版、非零項が少ない 998244353 は疎な漸化式、他は汎用版）
template <typename T>
std::vector<T> fps_inv(const std::vector<T>& f, std::size_t n);
template <typename T>
std::vector<T> fps_log(const std::vector<T>& f, std::size_t n);
template <typename T>
std::vector<T> fps_exp(const std::vector<T>& f, std::size_t n);

/// 多項式の和を返す。O(n)
template <typename T>
std::vector<T> poly_add(std::vector<T> a, const std::vector<T>& b) {
  if (a.size() < b.size()) a.resize(b.size(), T());
  for (std::size_t i = 0; i < b.size(); i++) a[i] += b[i];
  fps_detail::trim(a);
  return a;
}
/// 多項式の差を返す。O(n)
template <typename T>
std::vector<T> poly_sub(std::vector<T> a, const std::vector<T>& b) {
  if (a.size() < b.size()) a.resize(b.size(), T());
  for (std::size_t i = 0; i < b.size(); i++) a[i] -= b[i];
  fps_detail::trim(a);
  return a;
}
/// 多項式の積を返す（modint は NTT か任意 mod 畳み込み、それ以外は素朴法）。O(M(n))
template <typename T>
std::vector<T> poly_mul(const std::vector<T>& a, const std::vector<T>& b) {
  if (a.empty() || b.empty()) return {};
  if (std::min(a.size(), b.size()) <= 32) {
    std::vector<T> c(a.size() + b.size() - 1, T());
    for (std::size_t i = 0; i < a.size(); i++)
      for (std::size_t j = 0; j < b.size(); j++) c[i + j] += a[i] * b[j];
    return c;
  }
  if constexpr (fps_detail::is_modint_v<T>) {
    // 法が素数で、実際に必要な変換長 L に対応するときだけ直接 NTT（ntt.hpp と同じ判定。合成数 1048577 などは送らない）。
    // それ以外は convolution_mod（単一法か CRT。どちらも poly_mul を呼ばないので再帰しない）
    if (ntt_supports_mint<T>(ntt_length(a.size(), b.size()))) return convolution(a, b);
    std::vector<long long> x(a.size()), y(b.size());
    for (std::size_t i = 0; i < a.size(); i++) x[i] = a[i].val();
    for (std::size_t i = 0; i < b.size(); i++) y[i] = b[i].val();
    auto z = convolution_mod(x, y, static_cast<long long>(T::mod()));
    std::vector<T> c(z.size());
    for (std::size_t i = 0; i < z.size(); i++) c[i] = T(z[i]);
    return c;
  } else {
    std::vector<T> c(a.size() + b.size() - 1, T());
    for (std::size_t i = 0; i < a.size(); i++)
      for (std::size_t j = 0; j < b.size(); j++) c[i + j] += a[i] * b[j];
    return c;
  }
}

namespace fps_detail {
// 汎用版（任意の体。積は poly_mul）
template <typename T>
std::vector<T> inv_generic(const std::vector<T>& f, std::size_t n) {
  std::vector<T> g{T(1) / f[0]};
  for (std::size_t len = 1; len < n; len <<= 1) {
    // g ← g (2 - f g) mod x^{2len}
    auto fg = poly_mul(fps_detail::prefix(f, 2 * len), g);
    fg.resize(2 * len, T());
    for (auto& x : fg) x = -x;
    fg[0] += T(2);
    g = poly_mul(g, fg);
    g.resize(2 * len, T());
  }
  g.resize(n, T());
  return g;
}
}  // namespace fps_detail

/// {商, 余り} を返す（b の最高次は非零、末尾の 0 は落とす）。O(M(n))
template <typename T>
std::pair<std::vector<T>, std::vector<T>> poly_divmod(std::vector<T> a, std::vector<T> b) {
  fps_detail::trim(a), fps_detail::trim(b);
  assert(!b.empty());
  if (a.size() < b.size()) return {{}, a};
  const std::size_t q = a.size() - b.size() + 1;
  std::vector<T> quo;
  if (b.size() <= 32 || q <= 32) {
    std::vector<T> r = a;
    quo.assign(q, T());
    const T inv = T(1) / b.back();
    for (std::size_t i = q; i-- > 0;) {
      T c = r[i + b.size() - 1] * inv;
      quo[i] = c;
      if (c == T()) continue;
      for (std::size_t j = 0; j < b.size(); j++) r[i + j] -= c * b[j];
    }
    r.resize(b.size() - 1);
    fps_detail::trim(r), fps_detail::trim(quo);
    return {quo, r};
  }
  std::vector<T> ra(a.rbegin(), a.rend()), rb(b.rbegin(), b.rend());
  quo = poly_mul(fps_detail::prefix(ra, q), fps_inv(rb, q));
  quo.resize(q);
  std::reverse(quo.begin(), quo.end());
  auto r = poly_sub(a, poly_mul(b, quo));
  r.resize(std::min(r.size(), b.size() - 1));
  fps_detail::trim(r), fps_detail::trim(quo);
  return {quo, r};
}
/// 商を返す。O(M(n))
template <typename T>
std::vector<T> poly_div(const std::vector<T>& a, const std::vector<T>& b) {
  return poly_divmod(a, b).first;
}
/// 余りを返す。O(M(n))
template <typename T>
std::vector<T> poly_mod(const std::vector<T>& a, const std::vector<T>& b) {
  return poly_divmod(a, b).second;
}

/// 微分を返す。O(n)
template <typename T>
std::vector<T> fps_derivative(const std::vector<T>& f) {
  if (f.size() <= 1) return {};
  std::vector<T> r(f.size() - 1);
  for (std::size_t i = 1; i < f.size(); i++) r[i - 1] = f[i] * T(static_cast<long long>(i));
  return r;
}
/// 積分（定数項 0）を返す。O(n)
template <typename T>
std::vector<T> fps_integral(const std::vector<T>& f) {
  std::vector<T> r(f.size() + 1, T());
  for (std::size_t i = 0; i < f.size(); i++) r[i + 1] = f[i] / T(static_cast<long long>(i + 1));
  return r;
}

namespace fps_detail {
template <typename T>
std::vector<T> log_generic(const std::vector<T>& f, std::size_t n) {
  if (n == 0) return {};
  auto d = poly_mul(fps_derivative(prefix(f, n)), fps_inv(f, n));
  d.resize(n - 1 > 0 ? n - 1 : 0, T());
  auto r = fps_integral(d);
  r.resize(n, T());
  return r;
}
template <typename T>
std::vector<T> exp_generic(const std::vector<T>& f, std::size_t n) {
  std::vector<T> g{T(1)};
  for (std::size_t len = 1; len < n; len <<= 1) {
    // 出力に要る n 項までに留める（log が n 以上の項を求めると、小さい法で n 以上の数の逆元が要る）
    const std::size_t m = std::min(2 * len, n);
    auto h = fps_log(g, m);
    for (std::size_t i = 0; i < m; i++) h[i] = (i < f.size() ? f[i] : T()) - h[i];
    h[0] += T(1);
    g = poly_mul(g, h);
    g.resize(m, T());
  }
  g.resize(n, T());
  return g;
}

// 表現できない長さ（2 冪への切り上げの 2 倍が size_t に収まらないなど）は、どの経路でも速やかに停止する
template <typename T>
void check_length(std::size_t n) {
  if (n > std::vector<T>().max_size() / 4) ntt_detail::fail("fps: 要求された長さが大きすぎる");
}
// ---- NTT が使える modint 向けの高速版 ----
template <typename T>
bool fast_ok(std::size_t n) {
  if constexpr (is_modint_v<T>) {
    std::size_t L = 1;
    while (L < n) L <<= 1;
    return ntt_supports_mint<T>(2 * L);
  } else {
    return false;
  }
}
// 1..n−1 の逆元（法 p が素数で n <= p のとき）。v[i] = −⌊p/i⌋ v[p mod i]
template <typename T>
std::vector<T> inverses_table(std::size_t n) {
  std::vector<T> v(n);
  if (n > 1) v[1] = T(1);
  const std::uint64_t p = T::mod();
  for (std::size_t i = 2; i < n; i++) v[i] = -T(static_cast<long long>(p / i)) * v[static_cast<std::size_t>(p % i)];
  return v;
}
template <typename T>
std::vector<T> cut(const std::vector<T>& a, std::size_t n) {
  std::vector<T> b(n);
  std::copy_n(a.begin(), std::min(a.size(), n), b.begin());
  return b;
}
// 変換済みの x, y の点ごとの積を逆変換して x に
template <typename T>
void product_back(std::vector<T>& x, const std::vector<T>& y) {
  ntt_detail::xform_multiply(x, y);
  ntt_detail::xform_inverse(x);
}
template <typename T>
void forward(std::vector<T>& x) {
  ntt_detail::xform_forward(x);
}
// h = f^{-1} mod x^m（m = h.size()）を mod x^{2m} に伸ばす。長さ 2m の巡回積で fh の上半分は正確なので、
// 誤差 e = fh − 1（上半分だけ）を作り、h の上半分に −(e h) の上半分を追記する。長さ 2m の変換 5 回
template <typename T>
void extend_inverse(const std::vector<T>& f, std::vector<T>& h) {
  const std::size_t m = h.size(), l = 2 * m;
  auto a = cut(f, l), b = cut(h, l);
  forward(a);
  forward(b);
  product_back(a, b);
  std::fill_n(a.begin(), m, T());
  forward(a);
  product_back(a, b);
  h.resize(l);
  for (std::size_t i = m; i < l; i++) h[i] = -a[i];
}
template <typename T>
std::vector<T> inv_fast(const std::vector<T>& f, std::size_t n) {
  std::vector<T> g{T(1) / f[0]};
  while (g.size() < n) extend_inverse(f, g);
  g.resize(n);
  return g;
}
template <typename T>
std::vector<T> log_fast(const std::vector<T>& f, std::size_t n) {
  if (n < 2) return std::vector<T>(n, T());
  std::vector<T> d(n - 1);
  for (std::size_t i = 1; i < std::min(n, f.size()); i++) d[i - 1] = f[i] * T(static_cast<long long>(i));
  auto r = poly_mul(d, inv_fast(f, n - 1));
  r.resize(n);
  const auto iv = inverses_table<T>(n);
  for (std::size_t i = n - 1; i > 0; i--) r[i] = r[i - 1] * iv[i];
  r[0] = T();
  return r;
}
// g = exp(f) mod x^m と h = 1/g mod x^m を持ち回る。D は x 倍した微分。
// r = (Df)g − Dg は次数 m 未満が 0 なので、長さ 2m の巡回積 (Df)g の上半分が r。r h の上半分を係数 i で割ると
// δ = f − log g（次数 m 以上）。g に gδ の上半分を追記すると exp(f) が 2m 項まで決まる
template <typename T>
std::vector<T> exp_fast(const std::vector<T>& f, std::size_t n) {
  if (n == 0) return {};
  std::vector<T> g{T(1)}, h{T(1)};
  const auto iv = inverses_table<T>(n);
  for (std::size_t m = 1; m < n; m *= 2) {
    if (m > 1) extend_inverse(g, h);
    const std::size_t l = 2 * m, end = std::min(l, n);
    auto G = cut(g, l), H = cut(h, l);
    forward(G);
    forward(H);
    std::vector<T> a(l);
    for (std::size_t i = 1; i < std::min(end, f.size()); i++) a[i] = T(static_cast<long long>(i)) * f[i];
    forward(a);
    product_back(a, G);
    std::fill_n(a.begin(), m, T());
    forward(a);
    product_back(a, H);
    std::fill_n(a.begin(), m, T());
    for (std::size_t i = m; i < end; i++) a[i] *= iv[i];
    std::fill(a.begin() + static_cast<long>(end), a.end(), T());
    forward(a);
    product_back(a, G);
    g.insert(g.end(), a.begin() + static_cast<long>(m), a.begin() + static_cast<long>(end));
  }
  return g;
}
// ---- 非零項が少ない入力（法 998244353、定数項以外の非零項が 10 個以下）。O(n K) ----
// 和は 10 個の積 (p − 1)² まで uint64_t に収まるので、足してから 1 回だけ剰余を取る（他の法・大きい K には流用しない）
inline constexpr std::size_t sparse_max_terms = 10;
template <typename T>
bool sparse_terms(const std::vector<T>& f, std::size_t n, bool scale, std::vector<std::pair<std::size_t, std::uint32_t>>& terms) {
  terms.clear();
  for (std::size_t i = 1; i < std::min(n, f.size()); i++)
    if (f[i] != T()) {
      if (terms.size() == sparse_max_terms) return false;  // 11 項目で打ち切り
      terms.emplace_back(i, (scale ? T(static_cast<long long>(i)) * f[i] : f[i]).val());
    }
  return true;
}
// op 0: inv、1: log、2: exp
template <typename T>
std::vector<T> sparse_solve(int op, const std::vector<T>& f, std::size_t n, const std::vector<std::pair<std::size_t, std::uint32_t>>& terms) {
  constexpr std::uint64_t p = 998244353;
  static_assert((p - 1) * (p - 1) <= UINT64_MAX / sparse_max_terms);
  std::vector<T> a(n);
  if (n == 0) return a;
  if (op == 0) a[0] = T(1) / f[0];
  if (op == 2) a[0] = T(1);
  std::vector<T> iv;
  if (op != 0) iv = inverses_table<T>(n);
  for (std::size_t i = 1; i < n; i++) {
    std::uint64_t s = 0;
    for (auto [j, c] : terms) {
      if (j > i) break;
      s += static_cast<std::uint64_t>(c) * a[i - j].val();
    }
    const T t(static_cast<long long>(s % p));
    if (op == 0) a[i] = -a[0] * t;                                                                   // g_i = −g_0 Σ f_j g_{i−j}
    if (op == 1) a[i] = (i < f.size() ? T(static_cast<long long>(i)) * f[i] : T()) - t;              // b_i = i f_i − Σ f_j b_{i−j}
    if (op == 2) a[i] = t * iv[i];                                                                   // g_i = (Σ j f_j g_{i−j}) / i
  }
  if (op == 1)
    for (std::size_t i = 1; i < n; i++) a[i] *= iv[i];
  return a;
}
}  // namespace fps_detail

/// 1 / f の先頭 n 項を返す（f[0] は可逆）。O(M(n))
template <typename T>
std::vector<T> fps_inv(const std::vector<T>& f, std::size_t n) {
  assert(!f.empty() && f[0] != T());
  fps_detail::check_length<T>(n);
  if (n == 0) return {};
  if constexpr (std::is_same_v<T, modint998244353>) {
    std::vector<std::pair<std::size_t, std::uint32_t>> terms;
    if (fps_detail::sparse_terms(f, n, false, terms)) return fps_detail::sparse_solve(0, f, n, terms);
  }
  // 専用経路は modint のときだけ実体化する（double などでは汎用版だけをコンパイルする）
  if constexpr (fps_detail::is_modint_v<T>)
    if (fps_detail::fast_ok<T>(n)) return fps_detail::inv_fast(f, n);
  return fps_detail::inv_generic(f, n);
}
/// log f の先頭 n 項を返す（f[0] = 1）。O(M(n))
template <typename T>
std::vector<T> fps_log(const std::vector<T>& f, std::size_t n) {
  assert(!f.empty() && f[0] == T(1));
  fps_detail::check_length<T>(n);
  if (n == 0) return {};
  if constexpr (std::is_same_v<T, modint998244353>) {
    std::vector<std::pair<std::size_t, std::uint32_t>> terms;
    if (fps_detail::sparse_terms(f, n, false, terms)) return fps_detail::sparse_solve(1, f, n, terms);
  }
  // 専用経路は modint のときだけ実体化する（double などでは汎用版だけをコンパイルする）
  if constexpr (fps_detail::is_modint_v<T>)
    if (fps_detail::fast_ok<T>(n)) return fps_detail::log_fast(f, n);
  return fps_detail::log_generic(f, n);
}
/// exp f の先頭 n 項を返す（f[0] = 0）。O(M(n))
template <typename T>
std::vector<T> fps_exp(const std::vector<T>& f, std::size_t n) {
  assert(f.empty() || f[0] == T());
  fps_detail::check_length<T>(n);
  if (n == 0) return {};
  if constexpr (std::is_same_v<T, modint998244353>) {
    std::vector<std::pair<std::size_t, std::uint32_t>> terms;
    if (fps_detail::sparse_terms(f, n, true, terms)) return fps_detail::sparse_solve(2, f, n, terms);
  }
  // 専用経路は modint のときだけ実体化する（double などでは汎用版だけをコンパイルする）
  if constexpr (fps_detail::is_modint_v<T>)
    if (fps_detail::fast_ok<T>(n)) return fps_detail::exp_fast(f, n);
  return fps_detail::exp_generic(f, n);
}



/// f^k の先頭 n 項を返す（f の先頭の 0 も可）。O(M(n))
template <typename T>
std::vector<T> fps_pow(const std::vector<T>& f, std::uint64_t k, std::size_t n) {
  std::vector<T> res(n, T());
  if (n == 0) return res;
  if (k == 0) {
    res[0] = T(1);
    return res;
  }
  std::size_t t = 0;
  while (t < f.size() && f[t] == T()) t++;
  if (t == f.size() || (t > 0 && (k >= n || t * k >= n))) return res;
  const std::size_t shift = t * static_cast<std::size_t>(k);
  const std::size_t m = n - shift;
  const T c = f[t], ic = T(1) / c;
  std::vector<T> g(m, T());
  for (std::size_t i = 0; i < m && t + i < f.size(); i++) g[i] = f[t + i] * ic;
  auto lg = fps_log(g, m);
  T kk;
  if constexpr (fps_detail::is_modint_v<T>) kk = T(static_cast<long long>(k % T::mod()));
  else kk = T(static_cast<long long>(k));
  for (auto& x : lg) x *= kk;
  auto e = fps_exp(lg, m);
  T ck = T(1), base = c;
  for (std::uint64_t kk2 = k; kk2; kk2 >>= 1, base *= base)
    if (kk2 & 1) ck *= base;
  for (std::size_t i = 0; i < m; i++) res[shift + i] = e[i] * ck;
  return res;
}

/// √f の先頭 n 項を返す（s0² = f[0] の s0 を渡す）。O(M(n))
template <typename T>
std::vector<T> fps_sqrt(const std::vector<T>& f, std::size_t n, T s0) {
  assert(!f.empty() && f[0] != T() && s0 * s0 == f[0]);
  std::vector<T> g{s0};
  const T inv2 = T(1) / T(2);
  for (std::size_t len = 1; len < n; len <<= 1) {
    auto q = poly_mul(fps_detail::prefix(f, 2 * len), fps_inv(g, 2 * len));
    q.resize(2 * len, T());
    g.resize(2 * len, T());
    for (std::size_t i = 0; i < 2 * len; i++) g[i] = (g[i] + q[i]) * inv2;
  }
  g.resize(n, T());
  return g;
}

/// f(g(x)) の先頭 n 項を返す（g[0] = 0）。O(n M(n))
template <typename T>
std::vector<T> fps_compose(const std::vector<T>& f, const std::vector<T>& g, std::size_t n) {
  assert(g.empty() || g[0] == T());
  std::vector<T> res;
  const auto gg = fps_detail::prefix(g, n);
  for (std::size_t i = f.size(); i-- > 0;) {
    res = poly_mul(res, gg);
    res.resize(std::min(res.size(), n));
    if (res.empty()) res.push_back(T());
    res[0] += f[i];
  }
  res.resize(n, T());
  return res;
}

/// f(g(x)) = x となる g の先頭 n 項を返す（f[0] = 0、f[1] は可逆）。O(n M(n))
template <typename T>
std::vector<T> fps_compositional_inverse(const std::vector<T>& f, std::size_t n) {
  assert(f.size() >= 2 && f[0] == T() && f[1] != T());
  std::vector<T> res(n, T());
  if (n <= 1) return res;
  // h = x / f(x) = 1 / (f / x)、[x^k] g = (1/k) [x^{k-1}] h^k
  std::vector<T> fx(f.begin() + 1, f.end());
  auto h = fps_inv(fx, n - 1);
  std::vector<T> p{T(1)};
  for (std::size_t k = 1; k < n; k++) {
    p = poly_mul(p, h);
    p.resize(std::min(p.size(), n - 1));
    p.resize(n - 1, T());
    res[k] = p[k - 1] / T(static_cast<long long>(k));
  }
  return res;
}

/// f(x + c) の係数を返す。O(n²)
template <typename T>
std::vector<T> taylor_shift(const std::vector<T>& f, T c) {
  std::vector<T> res;
  for (std::size_t i = f.size(); i-- > 0;) {
    // res ← res (x + c) + f[i]
    res.push_back(T());
    for (std::size_t j = res.size() - 1; j > 0; j--) res[j] = res[j - 1] + res[j] * c;
    res[0] = res[0] * c + f[i];
  }
  return res;
}

/// 各 xs[i] での f の値を返す。O(M(n) log n)
template <typename T>
std::vector<T> multipoint_eval(const std::vector<T>& f, const std::vector<T>& xs) {
  const std::size_t m = xs.size();
  if (m == 0) return {};
  if (f.empty()) return std::vector<T>(m, T());
  if (m <= 32 || f.size() <= 32) {
    std::vector<T> res(m);
    for (std::size_t i = 0; i < m; i++) {
      T v = T();
      for (std::size_t j = f.size(); j-- > 0;) v = v * xs[i] + f[j];
      res[i] = v;
    }
    return res;
  }
  std::size_t sz = 1;
  while (sz < m) sz <<= 1;
  std::vector<std::vector<T>> tree(2 * sz, std::vector<T>{T(1)});
  for (std::size_t i = 0; i < m; i++) tree[sz + i] = {-xs[i], T(1)};
  for (std::size_t i = sz - 1; i >= 1; i--) tree[i] = poly_mul(tree[2 * i], tree[2 * i + 1]);
  std::vector<std::vector<T>> rem(2 * sz);
  rem[1] = poly_mod(f, tree[1]);
  std::vector<T> res(m);
  for (std::size_t i = 1; i < 2 * sz; i++) {
    if (i >= sz) {
      if (i - sz < m) res[i - sz] = rem[i].empty() ? T() : rem[i][0];
      continue;
    }
    rem[2 * i] = poly_mod(rem[i], tree[2 * i]);
    rem[2 * i + 1] = poly_mod(rem[i], tree[2 * i + 1]);
    rem[i].clear();
    rem[i].shrink_to_fit();
  }
  return res;
}

/// 点 (xs[i], ys[i]) を通る次数 n 未満の多項式を返す。O(n²)
template <typename T>
std::vector<T> interpolate(const std::vector<T>& xs, const std::vector<T>& ys) {
  assert(xs.size() == ys.size());
  const std::size_t n = xs.size();
  // 差分商
  std::vector<T> d(ys);
  for (std::size_t k = 1; k < n; k++)
    for (std::size_t i = n - 1; i >= k; i--) d[i] = (d[i] - d[i - 1]) / (xs[i] - xs[i - k]);
  // Horner で係数へ
  std::vector<T> res;
  for (std::size_t i = n; i-- > 0;) {
    res.push_back(T());
    for (std::size_t j = res.size() - 1; j > 0; j--) res[j] = res[j - 1] - res[j] * xs[i];
    res[0] = d[i] - res[0] * xs[i];
  }
  fps_detail::trim(res);
  return res;
}

/// f(0..n−1) = ys の補間多項式の f(x) を返す。O(n + log mod)
template <typename T>
T lagrange_equally_spaced(const std::vector<T>& ys, T x) {
  const std::size_t n = ys.size();
  if (n == 0) return T();
  std::vector<T> pre(n + 1, T(1)), suf(n + 1, T(1));
  for (std::size_t i = 0; i < n; i++) pre[i + 1] = pre[i] * (x - T(static_cast<long long>(i)));
  for (std::size_t i = n; i-- > 0;) suf[i] = suf[i + 1] * (x - T(static_cast<long long>(i)));
  std::vector<T> fact(n, T(1));
  for (std::size_t i = 1; i < n; i++) fact[i] = fact[i - 1] * T(static_cast<long long>(i));
  T inv_last = T(1) / fact[n - 1];
  std::vector<T> ifact(n);
  ifact[n - 1] = inv_last;
  for (std::size_t i = n - 1; i > 0; i--) ifact[i - 1] = ifact[i] * T(static_cast<long long>(i));
  T res = T();
  for (std::size_t i = 0; i < n; i++) {
    T term = ys[i] * pre[i] * suf[i + 1] * ifact[i] * ifact[n - 1 - i];
    if ((n - 1 - i) & 1) res -= term;
    else res += term;
  }
  return res;
}

/// 有限差分の表 d[k][i] を返す。O(n²)
template <typename T>
std::vector<std::vector<T>> finite_differences(const std::vector<T>& ys) {
  std::vector<std::vector<T>> d;
  if (ys.empty()) return d;
  d.push_back(ys);
  while (d.back().size() > 1) {
    const auto& p = d.back();
    std::vector<T> q(p.size() - 1);
    for (std::size_t i = 0; i + 1 < p.size(); i++) q[i] = p[i + 1] - p[i];
    d.push_back(q);
  }
  return d;
}

/// a[i] = Σ c[j] a[i−1−j] の a[n] を返す。O(k² log n)
template <typename T>
T kitamasa(const std::vector<T>& c, const std::vector<T>& a, std::uint64_t n) {
  const std::size_t k = c.size();
  assert(a.size() >= k);
  if (n < a.size()) return a[static_cast<std::size_t>(n)];
  if (k == 0) return T();
  // x^n mod (x^k - c[0] x^{k-1} - … - c[k-1]) を倍加で
  auto mulmod = [&](const std::vector<T>& p, const std::vector<T>& q) {
    std::vector<T> r(2 * k, T());
    for (std::size_t i = 0; i < k; i++)
      for (std::size_t j = 0; j < k; j++) r[i + j] += p[i] * q[j];
    for (std::size_t i = 2 * k - 1; i >= k; i--) {
      if (r[i] == T()) continue;
      for (std::size_t j = 0; j < k; j++) r[i - 1 - j] += r[i] * c[j];
    }
    r.resize(k);
    return r;
  };
  std::vector<T> res(k, T()), base(k, T());
  res[0] = T(1);
  if (k == 1) base[0] = c[0];
  else base[1] = T(1);
  for (std::uint64_t e = n; e; e >>= 1, base = mulmod(base, base))
    if (e & 1) res = mulmod(res, base);
  T v = T();
  for (std::size_t i = 0; i < k; i++) v += res[i] * a[i];
  return v;
}

/// [x^n] P(x) / Q(x) を返す（Q[0] は可逆）。O(M(k) log n)
template <typename T>
T bostan_mori(std::vector<T> P, std::vector<T> Q, std::uint64_t n) {
  assert(!Q.empty() && Q[0] != T());
  while (n > 0) {
    std::vector<T> Qm(Q);
    for (std::size_t i = 1; i < Qm.size(); i += 2) Qm[i] = -Qm[i];
    auto U = poly_mul(P, Qm), V = poly_mul(Q, Qm);
    P.clear(), Q.clear();
    for (std::size_t i = n & 1; i < U.size(); i += 2) P.push_back(U[i]);
    for (std::size_t i = 0; i < V.size(); i += 2) Q.push_back(V[i]);
    n >>= 1;
    if (P.empty()) return T();
  }
  return (P.empty() ? T() : P[0]) / Q[0];
}

/// 列 s に合う最短の線形漸化式の係数 c を返す。O(n²)
template <typename T>
std::vector<T> berlekamp_massey(const std::vector<T>& s) {
  std::vector<T> C{T(1)}, B{T(1)};
  std::size_t L = 0, m = 1;
  T b = T(1);
  for (std::size_t i = 0; i < s.size(); i++) {
    T d = T();
    for (std::size_t j = 0; j <= L && j < C.size(); j++) d += C[j] * s[i - j];
    if (d == T()) {
      m++;
      continue;
    }
    std::vector<T> Tm = C;
    T coef = d / b;
    if (C.size() < B.size() + m) C.resize(B.size() + m, T());
    for (std::size_t j = 0; j < B.size(); j++) C[j + m] -= coef * B[j];
    if (2 * L <= i) {
      L = i + 1 - L;
      B = Tm, b = d, m = 1;
    } else {
      m++;
    }
  }
  C.resize(L + 1, T());
  std::vector<T> res(L);
  for (std::size_t i = 0; i < L; i++) res[i] = -C[i + 1];
  return res;
}

}  // namespace amentorimaru

// END cpp/include/math/fps.hpp
