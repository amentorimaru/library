#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/convolution.hpp

// CONV-01 NTT 畳み込み / CONV-02 整数畳み込み / CONV-03 任意 mod 畳み込み / CONV-04 実数 FFT
// CONV-05 巡回畳み込み / CONV-06 オンライン畳み込み
//
// - ntt(a, inverse)、convolution(a, b)、convolution_ntt<P>(a, b)、ntt_traits など単一法の部品は ntt.hpp（ここから include）。
//   単一法だけで済む提出は ntt.hpp だけを include すると CRT と実数 FFT が入らない。
// - convolution_ll(a, b)  long long の列の積を 3 つの NTT 素数と CRT で正確に（結果の各係数が long long に
//   収まること。変換長は 2^24 まで、超えると異常終了）。O(L log L)
// - convolution_mod(a, b, m = 998244353)  任意の法 m（1 <= m < 2^31）での積（値は 0..m-1、入力は負でも可）。
//   経路は convolution_mod_route(n, m_len, m) で、入力の長さと法だけから次の順に決まる。
//   empty（どちらか空 → 空列）、zero（法 1 → 全 0）、naive（短い側 40 以下 → 法 m で直接。128 bit に足して最後に剰余）、
//   single（登録した NTT 用 12 法で変換長が対応範囲内 → その法の単一 NTT。998244353 は 2^23 まで。998244353 と ★ 3 法は
//   固定法、残り 8 法は専用の実行時 modint 1 種類を共有して実体化を抑える）、
//   crt（変換長 2^24 以下かつ min(n, m_len)·(m − 1)² < P1·P2·P3 ≈ 5.95×10^25 → 3 素数 CRT。
//   1000000007・1000000009 と表外の法、単一法の上限超過はここ）、unsupported（どれも不可 → 配列を作る前に異常終了）。
//   結果長 n + m_len − 1 か変換長が size_t で表せない場合も unsupported。単一法と CRT は互いを呼ばない。O(L log L)
// - fft(a, inverse)  std::complex<double> の列（長さ 2 冪）を変換。inverse なら 1/n 倍まで。
//   convolution_double(a, b)  実数列の積（誤差あり）。O(L log L)
// - cyclic_convolution(a, b)  長さ n の 2 列で c[k] = Σ_{(i+j) mod n = k} a[i] b[j]。mint 列なら NTT、
//   long long 列なら convolution_ll を使う。O(n log n)
// - OnlineConvolution<mint> oc  push(a_i, b_i) は a_0..a_i, b_0..b_i が揃った時点の積の i 次係数を返す。
//   2 冪の正方形ブロックに分けて合計 O(n log² n)
// 型の既定: OnlineConvolution の mint を省略すると modint998244353。convolution_mod の法を省略すると 998244353。

#include <algorithm>
#include <cassert>
#include <complex>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <vector>

#include "modint.hpp"
#include "ntt.hpp"

namespace amentorimaru {

namespace conv_detail {
constexpr std::uint32_t P1 = 754974721, P2 = 167772161, P3 = 469762049;
using m1 = StaticModInt<P1>;
using m2 = StaticModInt<P2>;
using m3 = StaticModInt<P3>;
template <typename U>
std::vector<U> to_mod(const std::vector<long long>& a) {
  std::vector<U> r(a.size());
  for (std::size_t i = 0; i < a.size(); i++) r[i] = U(a[i]);
  return r;
}
// 3 つの剰余から x mod (P1 P2 P3) を x = r1 + P1 (t2 + P2 t3) の形で（0 <= t2 < P2, 0 <= t3 < P3）
struct Garner {
  std::uint64_t r1, t2, t3;
};
inline std::vector<Garner> crt3(const std::vector<long long>& a, const std::vector<long long>& b) {
  auto c1 = convolution(to_mod<m1>(a), to_mod<m1>(b));
  auto c2 = convolution(to_mod<m2>(a), to_mod<m2>(b));
  auto c3 = convolution(to_mod<m3>(a), to_mod<m3>(b));
  const m2 inv1_2 = m2(P1).inv();
  const m3 inv12_3 = (m3(P1) * m3(P2)).inv();
  std::vector<Garner> res(c1.size());
  for (std::size_t i = 0; i < c1.size(); i++) {
    std::uint64_t r1 = c1[i].val();
    m2 t2 = (c2[i] - m2(static_cast<long long>(r1))) * inv1_2;
    m3 t3 = (c3[i] - m3(static_cast<long long>(r1)) - m3(P1) * m3(static_cast<long long>(t2.val()))) * inv12_3;
    res[i] = {r1, t2.val(), t3.val()};
  }
  return res;
}
}  // namespace conv_detail

/// long long 列の積を正確に返す（3 素数 NTT と CRT、各係数が long long に収まること）。O(L log L)
inline std::vector<long long> convolution_ll(const std::vector<long long>& a, const std::vector<long long>& b) {
  if (a.empty() || b.empty()) return {};
  using namespace conv_detail;
  if (std::min(a.size(), b.size()) > 40 && ntt_length(a.size(), b.size()) > (std::size_t(1) << 24))
    ntt_detail::fail("convolution_ll: 変換長が 3 素数の共通上限 2^24 を超える");
  auto g = crt3(a, b);
  std::vector<long long> res(g.size());
  const __int128 M = static_cast<__int128>(P1) * P2 * P3;
  for (std::size_t i = 0; i < g.size(); i++) {
    __int128 x = static_cast<__int128>(g[i].r1) + static_cast<__int128>(P1) * (static_cast<__int128>(g[i].t2) + static_cast<__int128>(P2) * g[i].t3);
    if (x > M / 2) x -= M;
    res[i] = static_cast<long long>(x);
  }
  return res;
}

// convolution_mod の経路。入力の長さと法だけで決まる（巨大な配列を作らずに検査できる）
/// convolution_mod が選ぶ計算方法
enum class ConvRoute { empty, zero, naive, single, crt, unsupported };

namespace conv_detail {
inline constexpr std::size_t naive_threshold = 40;
inline constexpr std::size_t crt_max_length = std::size_t(1) << 24;  // ★ 3 法の共通上限
// CRT で一意に復元できるか：正規化後の係数は 0..mod−1 なので、各出力係数は min(n, m)·(mod − 1)² 以下
inline bool crt_recoverable(std::size_t n, std::size_t m, long long mod) {
  const unsigned __int128 M = static_cast<unsigned __int128>(P1) * P2 * P3;
  const unsigned __int128 c = static_cast<unsigned __int128>(mod - 1) * static_cast<unsigned __int128>(mod - 1);
  return static_cast<unsigned __int128>(std::min(n, m)) * c < M;
}
}  // namespace conv_detail

/// 長さ n, m と法 mod で convolution_mod が使う方法を返す。O(1)
inline ConvRoute convolution_mod_route(std::size_t n, std::size_t m, long long mod) {
  if (!(1 <= mod && mod < (1LL << 31))) ntt_detail::fail("convolution_mod: 法は 1 以上 2^31 未満");
  if (n == 0 || m == 0) return ConvRoute::empty;
  if (!ntt_result_length_ok(n, m)) return ConvRoute::unsupported;  // 結果長が size_t で表せない
  if (mod == 1) return ConvRoute::zero;
  if (std::min(n, m) <= conv_detail::naive_threshold) return ConvRoute::naive;
  const std::size_t L = ntt_length(n, m);
  if (L == 0) return ConvRoute::unsupported;  // 変換長が size_t で表せない
  const int i = ntt_table_index(static_cast<std::uint32_t>(mod));
  if (0 <= i && i < ntt_registered_count && L <= (std::size_t(1) << ntt_prime_table[i].k)) return ConvRoute::single;
  if (L <= conv_detail::crt_max_length && conv_detail::crt_recoverable(n, m, mod)) return ConvRoute::crt;
  return ConvRoute::unsupported;
}

namespace conv_detail {
// 登録した 12 法への振り分け。998244353 と CRT 用の ★ 3 法は固定法の NTT（★ 3 法は crt3 でも使うので追加の実体化は無い）。
// 残りの 8 法は専用の実行時 modint 1 種類で共有し、コンパイル時間と提出コードの増加を抑える（根は表の ω を使う）
using single_dyn = DynamicModInt<-20261226>;
template <typename mint>
std::vector<long long> single_run(const std::vector<long long>& a, const std::vector<long long>& b) {
  std::vector<mint> x(a.size()), y(b.size());
  for (std::size_t i = 0; i < a.size(); i++) x[i] = mint(a[i]);
  for (std::size_t i = 0; i < b.size(); i++) y[i] = mint(b[i]);
  auto z = convolution(std::move(x), std::move(y));
  std::vector<long long> r(z.size());
  for (std::size_t i = 0; i < z.size(); i++) r[i] = static_cast<long long>(z[i].val());
  return r;
}
inline std::vector<long long> single_dispatch(const std::vector<long long>& a, const std::vector<long long>& b, std::uint32_t mod) {
  switch (mod) {
    case 998244353: return convolution_ntt<998244353>(a, b);
    case P1: return single_run<m1>(a, b);
    case P2: return single_run<m2>(a, b);
    case P3: return single_run<m3>(a, b);
    default:
      single_dyn::set_mod(mod);
      return single_run<single_dyn>(a, b);
  }
}
}  // namespace conv_detail

/// 任意の法 m（1 <= m < 2^31）で列の積を返す（入力は負でも可）。O(L log L)
inline std::vector<long long> convolution_mod(const std::vector<long long>& a, const std::vector<long long>& b, long long m = 998244353) {
  using namespace conv_detail;
  const ConvRoute route = convolution_mod_route(a.size(), b.size(), m);  // 法の範囲もここで確認
  switch (route) {
    case ConvRoute::empty:
      return {};
    case ConvRoute::zero:
      return std::vector<long long>(a.size() + b.size() - 1, 0);
    case ConvRoute::unsupported:
      ntt_detail::fail("convolution_mod: 変換長が 2^24 を超えるか、係数が 3 素数の CRT の復元範囲を超える");
    default:
      break;
  }
  std::vector<long long> x(a), y(b);
  for (auto& v : x) v = ((v % m) + m) % m;
  for (auto& v : y) v = ((v % m) + m) % m;
  if (route == ConvRoute::naive) {
    // 積は (m − 1)² < 2^62、短い側は 40 以下なので 128 bit に足し込んで最後に 1 回だけ剰余を取る
    const std::uint64_t um = static_cast<std::uint64_t>(m);
    const auto& s = x.size() <= y.size() ? x : y;
    const auto& l = x.size() <= y.size() ? y : x;
    std::vector<unsigned __int128> c(a.size() + b.size() - 1, 0);
    for (std::size_t i = 0; i < s.size(); i++) {
      const std::uint64_t si = static_cast<std::uint64_t>(s[i]);
      for (std::size_t j = 0; j < l.size(); j++) c[i + j] += static_cast<unsigned __int128>(si * static_cast<std::uint64_t>(l[j]));
    }
    std::vector<long long> r(c.size());
    for (std::size_t i = 0; i < c.size(); i++) r[i] = static_cast<long long>(c[i] % um);
    return r;
  }
  if (route == ConvRoute::single) return single_dispatch(x, y, static_cast<std::uint32_t>(m));
  auto g = crt3(x, y);
  std::vector<long long> res(g.size());
  const unsigned long long um = static_cast<unsigned long long>(m);
  const unsigned long long p1 = P1 % um, p12 = static_cast<unsigned long long>(static_cast<__int128>(P1) * P2 % um);
  for (std::size_t i = 0; i < g.size(); i++) {
    unsigned __int128 v = g[i].r1 % um + static_cast<unsigned __int128>(p1) * (g[i].t2 % um) + static_cast<unsigned __int128>(p12) * (g[i].t3 % um);
    res[i] = static_cast<long long>(v % um);
  }
  return res;
}

/// 複素数列（長さ 2 冪）を FFT する（inverse なら逆変換で 1/n 倍）。O(n log n)
inline void fft(std::vector<std::complex<double>>& a, bool inverse) {
  const std::size_t n = a.size();
  if (n <= 1) return;
  assert((n & (n - 1)) == 0);
  for (std::size_t i = 1, j = 0; i < n; i++) {
    std::size_t bit = n >> 1;
    for (; j & bit; bit >>= 1) j ^= bit;
    j ^= bit;
    if (i < j) std::swap(a[i], a[j]);
  }
  const double PI = 3.14159265358979323846;
  for (std::size_t len = 1; len < n; len <<= 1) {
    std::vector<std::complex<double>> w(len);
    for (std::size_t j = 0; j < len; j++) {
      double ang = PI * static_cast<double>(j) / static_cast<double>(len) * (inverse ? -1 : 1);
      w[j] = {std::cos(ang), std::sin(ang)};
    }
    for (std::size_t i = 0; i < n; i += 2 * len)
      for (std::size_t j = 0; j < len; j++) {
        auto u = a[i + j], v = a[i + j + len] * w[j];
        a[i + j] = u + v;
        a[i + j + len] = u - v;
      }
  }
  if (inverse)
    for (auto& x : a) x /= static_cast<double>(n);
}

/// 実数列の積を FFT で返す（誤差あり）。O(L log L)
inline std::vector<double> convolution_double(const std::vector<double>& a, const std::vector<double>& b) {
  if (a.empty() || b.empty()) return {};
  const std::size_t n = a.size() + b.size() - 1;
  std::size_t L = 1;
  while (L < n) L <<= 1;
  // 実部に a、虚部に b を入れて 1 回の変換で済ませる
  std::vector<std::complex<double>> c(L);
  for (std::size_t i = 0; i < a.size(); i++) c[i].real(a[i]);
  for (std::size_t i = 0; i < b.size(); i++) c[i].imag(b[i]);
  fft(c, false);
  for (auto& x : c) x *= x;  // (a + ib)^2 = a² - b² + 2iab
  fft(c, true);
  std::vector<double> r(n);
  for (std::size_t i = 0; i < n; i++) r[i] = c[i].imag() / 2;
  return r;
}

/// 長さ n の巡回畳み込みを返す（mint は NTT、long long は convolution_ll）。O(n log n)
template <typename T>
std::vector<T> cyclic_convolution(const std::vector<T>& a, const std::vector<T>& b) {
  assert(a.size() == b.size());
  const std::size_t n = a.size();
  std::vector<T> c;
  if constexpr (std::is_same_v<T, long long>) c = convolution_ll(a, b);
  else c = convolution(a, b);
  std::vector<T> r(n, T());
  for (std::size_t i = 0; i < c.size(); i++) r[i % n] += c[i];
  return r;
}

/// 係数が 1 つずつ届く 2 列の積を順に求める（オンライン畳み込み）
template <typename mint = modint998244353>
struct OnlineConvolution {
  std::vector<mint> a, b, c;
  /// a_i, b_i を加え、積の i 次の係数を返す。合計 O(n log² n)
  mint push(mint x, mint y) {
    a.push_back(x), b.push_back(y);
    const std::size_t n = a.size() - 1;
    if (c.size() < 2 * n + 2) c.resize(2 * n + 2);
    // 時刻 n = (p+1)s - 2 に正方形 [n-s+1, n] × [s-1, 2s-2]（と対称形）を計算する
    for (std::size_t s = 1; (n + 2) % s == 0 && (n + 2) / s >= 2; s <<= 1) {
      const std::size_t p = (n + 2) / s - 1, lo = n + 1 - s;
      auto block = [&](const std::vector<mint>& u, std::size_t ul, const std::vector<mint>& v, std::size_t vl) {
        std::vector<mint> x1(u.begin() + static_cast<long>(ul), u.begin() + static_cast<long>(ul + s));
        std::vector<mint> y1(v.begin() + static_cast<long>(vl), v.begin() + static_cast<long>(vl + s));
        auto z = convolution(x1, y1);
        if (c.size() < ul + vl + z.size()) c.resize(ul + vl + z.size());
        for (std::size_t i = 0; i < z.size(); i++) c[ul + vl + i] += z[i];
      };
      block(a, lo, b, s - 1);
      if (p >= 2) block(b, lo, a, s - 1);
    }
    return c[n];
  }
};

}  // namespace amentorimaru

// END cpp/include/math/convolution.hpp
