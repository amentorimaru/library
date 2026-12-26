#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/ntt.hpp

// CONV-01 NTT 畳み込み（単一法）。3 素数の復元（convolution_ll・convolution_mod）や実数 FFT は convolution.hpp。
// 単一法で済む提出ではこのヘッダだけを include すれば、展開後に CRT や FFT の処理が入らない。
// 出典：本ライブラリの旧 convolution.hpp の ntt・根の表・単一法 convolution を移したもの（反復型 Cooley–Tukey）。
// 法・原始根・ω の定数は ntt_primes.hpp にだけ置く。
//
// - ntt_length(n, m)  長さ n と m の積に必要な変換長（結果長 n + m − 1 以上の最小の 2 冪）。空なら 0。
//   結果長か次の 2 冪が size_t で表せないときも 0 を返す（どの判定でも 0 は非対応）。O(log L)
// - ntt_supports_mint<mint>(L)  その modint の現在の法で変換長 L の NTT ができるか（静的な法はコンパイル時の値）
// - ntt(a, inverse)  modint の列 a をその場で変換（inverse なら 1/n 倍まで）。長さ n は 2 冪で、法が素数かつ
//   n <= 2^max_log であること。満たさなければ NDEBUG でも標準エラーに理由を出して std::abort（誤った値は返さない）。
//   段ごとの根は ω（表の法は定数、表外は法ごとに 1 回だけ求めて再利用）から二乗で作り、使った段までだけ確保する。
//   動的な modint で法を変えると根の表を作り直す。O(n log n)
// - convolution(a, b)  modint の列の積。短い側が 40 以下なら素朴法（どの法でも可）、それ以外は NTT。
//   変換長が法に対応しなければ上と同じく異常終了する（長い列で任意の法を使うなら convolution.hpp の convolution_mod）。
//   StaticModInt<P> は表外の素数でも従来どおり使える。O(L log L)
// - convolution_ntt<P = 998244353>(a, b)  const vector<long long>& の 2 列の積を mod P で（各係数は [0, P)、入力は負でも可）。
//   空なら空列。単一法専用で CRT には回さない。P が素数でなければコンパイルエラー。変換が必要で長さが非対応なら
//   異常終了する。convolution_ntt_supported<P>(n, m) で事前に判定できる（空なら真、結果長が size_t で
//   表せなければ偽、それ以外で短い側が 40 以下なら素朴法になるので真）。
//   実体化されるのは明示した P（省略時は 998244353）だけ
// - AVX2：法 998244353 の convolution（と fps.hpp の高速版）は、CPU が AVX2 に対応していれば内部で AVX2 版の変換を使う
//   （長さ 16 以上 2^23 以下。関数ごとの target 属性で、-mavx2 なしでもビルドでき、非対応の CPU では通常版）。
//   ntt_use_avx2(false) で通常版に戻せる。AMENTORIMARU_NO_AVX2 を定義すると AVX2 の処理自体を含めない。
//   公開の ntt(a, inverse) の並び・往復は通常版のまま変わらない

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <type_traits>
#include <vector>

#include "modint.hpp"
#include "ntt_avx2.hpp"
#include "ntt_primes.hpp"

namespace amentorimaru {

namespace ntt_detail {
[[noreturn]] inline void fail(const char* msg) {
  std::fputs(msg, stderr);
  std::fputc('\n', stderr);
  std::abort();
}
}  // namespace ntt_detail

// 結果長 n + m − 1 が size_t で表せるか（n, m >= 1）
/// 長さ n と m の積の結果長が size_t で表せるか。O(1)
constexpr bool ntt_result_length_ok(std::size_t n, std::size_t m) { return n - 1 <= SIZE_MAX - m; }
/// 長さ n, m の積に必要な変換長（2 冪）を返す（空や表せなければ 0）。O(log L)
constexpr std::size_t ntt_length(std::size_t n, std::size_t m) {
  if (n == 0 || m == 0) return 0;
  if (!ntt_result_length_ok(n, m)) return 0;  // 結果長が表せない
  const std::size_t len = n + m - 1;
  std::size_t L = 1;
  while (L < len) {
    if (L > SIZE_MAX / 2) return 0;  // 次の 2 冪が表せない
    L <<= 1;
  }
  return L;
}

namespace ntt_detail {
template <typename T>
struct is_static_modint : std::false_type {};
template <std::uint32_t M>
struct is_static_modint<StaticModInt<M>> : std::true_type {};
template <typename mint>
struct RootTable {
  // rt[j] は半分の長さ 2^j の段のひねり因子（位数 2^(j+1) の根 w_j の 0..2^j−1 乗）。irt は逆変換用。
  // 作ったときの法を覚え、法が変わったら作り直す
  std::uint32_t mod = 0;
  int k = -1;                    // 対応する最大の指数（法が素数でなければ -1）
  std::uint32_t omega = 0;       // 位数 2^k の根 ω
  std::vector<std::vector<mint>> rt, irt;
  void sync() {
    const std::uint32_t m = mint::mod();
    if (m == mod) return;  // mod の初期値 0 はどの法とも異なる
    mod = m;
    rt.clear(), irt.clear();
    if constexpr (is_static_modint<mint>::value) {
      using tr = ntt_traits<mint::mod()>;  // 表の法は定数、表外はコンパイル時に素数判定してから求めた値
      k = tr::max_log, omega = tr::root;
    } else {
      k = ntt_max_log(m);  // 表を先に引き、表外は素数判定（合成数は根の探索に渡さない）
      if (k < 0) {
        omega = 0;
      } else {
        const int i = ntt_table_index(m);
        const std::uint32_t g = i >= 0 ? ntt_prime_table[i].g : find_primitive_root(m);
        omega = i >= 0 ? ntt_prime_table[i].root : pow_mod(g, (m - 1) >> k, m);
      }
    }
  }
  void ensure(int lg) {
    sync();
    if (lg + 1 > k) fail("ntt: 変換長がこの法で対応する 2 冪を超えている（または法が素数でない）");
    while (static_cast<int>(rt.size()) <= lg) {
      const int j = static_cast<int>(rt.size());
      const std::size_t len = std::size_t(1) << j;
      // w_j = ω^(2^(k−j−1))：ω から二乗を繰り返す（逆方向は ω の逆元から同様に）
      mint w = mint(static_cast<long long>(omega));
      for (int t = 0; t < k - j - 1; t++) w *= w;
      const mint iw = w.inv();
      std::vector<mint> a(len), b(len);
      mint x = 1, y = 1;
      for (std::size_t i = 0; i < len; i++) a[i] = x, b[i] = y, x *= w, y *= iw;
      rt.push_back(std::move(a));
      irt.push_back(std::move(b));
    }
  }
};
template <typename mint>
RootTable<mint>& roots() {
  static RootTable<mint> t;
  return t;
}
}  // namespace ntt_detail

// modint の型 mint で長さ L の NTT ができるか（静的な法はコンパイル時の値、動的な法は現在の法で判定）
/// その modint の法で変換長 L の NTT ができるか。O(log)
template <typename mint>
bool ntt_supports_mint(std::size_t L) {
  if (L == 0 || (L & (L - 1)) != 0) return false;
  int k;
  if constexpr (ntt_detail::is_static_modint<mint>::value) {
    k = ntt_traits<mint::mod()>::max_log;
  } else {
    auto& t = ntt_detail::roots<mint>();
    t.sync();
    k = t.k;
  }
  int lg = 0;
  while ((std::size_t(1) << lg) < L) lg++;
  return lg <= k;
}

/// modint の列をその場で NTT する（長さは 2 冪、inverse なら逆変換で 1/n 倍）。O(n log n)
template <typename mint>
void ntt(std::vector<mint>& a, bool inverse) {
  const std::size_t n = a.size();
  if (n <= 1) return;
  if ((n & (n - 1)) != 0) ntt_detail::fail("ntt: 長さが 2 冪でない");
  int lg = 0;
  while ((std::size_t(1) << lg) < n) lg++;
  auto& rt = ntt_detail::roots<mint>();
  rt.ensure(lg - 1);
  for (std::size_t i = 1, j = 0; i < n; i++) {
    std::size_t bit = n >> 1;
    for (; j & bit; bit >>= 1) j ^= bit;
    j ^= bit;
    if (i < j) std::swap(a[i], a[j]);
  }
  for (int k = 0; (std::size_t(1) << k) < n; k++) {
    const std::size_t len = std::size_t(1) << k;
    const auto& w = inverse ? rt.irt[static_cast<std::size_t>(k)] : rt.rt[static_cast<std::size_t>(k)];
    for (std::size_t i = 0; i < n; i += 2 * len)
      for (std::size_t j = 0; j < len; j++) {
        mint u = a[i + j], v = a[i + j + len] * w[j];
        a[i + j] = u + v;
        a[i + j + len] = u - v;
      }
  }
  if (inverse) {
    mint inv_n = mint(static_cast<long long>(n)).inv();
    for (auto& x : a) x *= inv_n;
  }
}

namespace ntt_detail {
// AVX2 版を使うか（既定は CPU が対応していれば真）。ntt_use_avx2 で切り替える
inline bool& avx2_flag() {
  static bool on = ntt_avx2::cpu_has_avx2();
  return on;
}
inline bool avx2_active() { return ntt_avx2::compiled && avx2_flag(); }
// 「順変換 → 点ごとの積 → 逆変換」の対で使う内部変換。法 998244353 で長さ 16 以上 2^23 以下なら AVX2 版、
// それ以外は公開 ntt と modint の積。どちらを使うかは型と長さだけで決まるので、対の中で混ざらない。
// 周波数領域の並びと値の範囲は版ごとに異なるので、この 3 関数の外で周波数領域の値を使わない
template <typename mint>
bool use_avx2(std::size_t n) {
  if constexpr (std::is_same_v<mint, modint998244353> && ntt_avx2::compiled) {
    static_assert(sizeof(mint) == 4 && std::is_standard_layout_v<mint> && std::is_trivially_copyable_v<mint>);
    return n >= 16 && n <= (std::size_t(1) << 23) && (n & (n - 1)) == 0 && avx2_active();
  } else {
    return false;
  }
}
template <typename mint>
void xform_forward(std::vector<mint>& a) {
#ifdef AMENTORIMARU_NTT_AVX2
  if (use_avx2<mint>(a.size())) return ntt_avx2::run<false>(a.data(), a.size());
#endif
  ntt(a, false);
}
template <typename mint>
void xform_inverse(std::vector<mint>& a) {
#ifdef AMENTORIMARU_NTT_AVX2
  if (use_avx2<mint>(a.size())) return ntt_avx2::run<true>(a.data(), a.size());
#endif
  ntt(a, true);
}
template <typename mint>
void xform_multiply(std::vector<mint>& a, const std::vector<mint>& b) {
#ifdef AMENTORIMARU_NTT_AVX2
  if (use_avx2<mint>(a.size())) return ntt_avx2::pointwise(a.data(), b.data(), a.size());
#endif
  for (std::size_t i = 0; i < a.size(); i++) a[i] *= b[i];
}
}  // namespace ntt_detail

// AVX2 版の利用を切り替える（CPU が非対応、または AMENTORIMARU_NO_AVX2 なら常に偽）。切り替え後の状態を返す
/// AVX2 版の利用を切り替え、切り替え後の状態を返す。O(1)
inline bool ntt_use_avx2(bool on) {
  ntt_detail::avx2_flag() = on && ntt_avx2::cpu_has_avx2();
  return ntt_detail::avx2_active();
}

/// modint の列の積を返す（短い側 40 以下は素朴法、他は NTT）。O(L log L)
template <typename mint>
std::vector<mint> convolution(std::vector<mint> a, std::vector<mint> b) {
  if (a.empty() || b.empty()) return {};
  const std::size_t n = a.size() + b.size() - 1;
  if (std::min(a.size(), b.size()) <= 40) {
    std::vector<mint> c(n);
    for (std::size_t i = 0; i < a.size(); i++)
      for (std::size_t j = 0; j < b.size(); j++) c[i + j] += a[i] * b[j];
    return c;
  }
  const std::size_t L = ntt_length(a.size(), b.size());
  if (!ntt_supports_mint<mint>(L)) ntt_detail::fail("convolution: 必要な変換長がこの法の NTT で扱えない（convolution_mod を使う）");
  a.resize(L), b.resize(L);
  ntt_detail::xform_forward(a), ntt_detail::xform_forward(b);
  ntt_detail::xform_multiply(a, b);
  ntt_detail::xform_inverse(a);
  a.resize(n);
  return a;
}

/// convolution_ntt<P> が長さ n, m で使えるか。O(1)
template <std::uint32_t P = 998244353>
bool convolution_ntt_supported(std::size_t n, std::size_t m) {
  if (n == 0 || m == 0) return true;
  if (!ntt_result_length_ok(n, m)) return false;  // 結果長が表せない
  if (std::min(n, m) <= 40) return true;
  return ntt_traits<P>::supports_length(ntt_length(n, m));  // 表せない変換長は 0 で、supports_length(0) は偽
}

/// long long の 2 列の積を mod P で返す（入力は負でも可）。O(L log L)
template <std::uint32_t P = 998244353>
std::vector<long long> convolution_ntt(const std::vector<long long>& a, const std::vector<long long>& b) {
  static_assert(ntt_traits<P>::is_prime, "convolution_ntt: P は素数（NTT 向きの素数）であること");
  using mint = StaticModInt<P>;
  if (a.empty() || b.empty()) return {};
  if (!convolution_ntt_supported<P>(a.size(), b.size())) ntt_detail::fail("convolution_ntt: 必要な変換長が法 P の NTT で扱えない");
  std::vector<mint> x(a.size()), y(b.size());
  for (std::size_t i = 0; i < a.size(); i++) x[i] = mint(a[i]);
  for (std::size_t i = 0; i < b.size(); i++) y[i] = mint(b[i]);
  auto z = convolution(std::move(x), std::move(y));
  std::vector<long long> r(z.size());
  for (std::size_t i = 0; i < z.size(); i++) r[i] = static_cast<long long>(z[i].val());
  return r;
}

}  // namespace amentorimaru
// END cpp/include/math/ntt.hpp
