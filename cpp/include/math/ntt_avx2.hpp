#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/math/ntt_avx2.hpp

// CONV-01 の内部処理：法 998244353 専用の AVX2 変換（ntt.hpp から include。単独では使わない）。
// 出典：guide/fps-performance.md の試作（bench/fps/simd.hpp）を、関数ごとの target 属性と実行時判定に直したもの。
// 全体への target pragma は使わない。AVX2 非対応の CPU では呼ばれない（ntt_detail::avx2_active() が偽）。
// AMENTORIMARU_NO_AVX2 を定義するか x86-64 以外では、この処理を含めない。
//
// 内部表現（公開 ntt とは別物）
// - 周波数領域は独自の並び（ビット反転を省く）で、値は [0, 2p) の 32 bit。modint の演算に渡さない。
// - 回転因子は R = 2^32 倍で保存。点ごとの積（Montgomery 乗算）で R^{-1} 倍になり、逆変換の最後に R²/L を
//   Montgomery 乗算して [0, p) の通常の値に戻す。したがって「順変換 → 点ごとの積 1 回 → 逆変換」の対でだけ使う。
// - p < 2^30 なので内部値 [0, 2p) どうしの積は 4p² < p·2^32 で、Montgomery 乗算の前提を満たす。
// - バッファは呼び出し側の vector<modint998244353> をそのまま使う（追加のコピーなし）。添字・ポインタの加算は
//   modint の配列として行い、32 bit 値の列とみなすのは SIMD の load・put の 1 命令ごとの読み書きだけ。
//   周波数領域のあいだは modint の要素が [0, 2p) の内部値を持つので、xform_* の外へ出さない。
// - 長さは 16 以上の 2 冪で 2^23 以下（呼び出し側が確認する）。根の表は静的で、単一スレッドを前提にする。

#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <vector>

#if !defined(AMENTORIMARU_NO_AVX2) && (defined(__x86_64__) || defined(__i386__)) && defined(__GNUC__)
#define AMENTORIMARU_NTT_AVX2 1
#include <immintrin.h>
#endif

namespace amentorimaru {
namespace ntt_avx2 {

#ifdef AMENTORIMARU_NTT_AVX2
using W = __m256i;
using U = std::uint32_t;
inline constexpr U P = 998244353;
inline constexpr U R1 = static_cast<U>((std::uint64_t(1) << 32) % P);  // R mod p
constexpr U neg_inv_free() {  // p^{-1} mod 2^32
  U x = 1;
  for (int i = 0; i < 5; i++) x *= 2 - P * x;
  return x;
}
inline constexpr U PINV = neg_inv_free();
static_assert(static_cast<U>(PINV * P) == 1 && P < (1u << 30));

constexpr U mulmod(U a, U b) { return static_cast<U>(static_cast<std::uint64_t>(a) * b % P); }
constexpr U powmod(U a, std::uint64_t e) {
  U r = 1;
  for (; e; e >>= 1, a = mulmod(a, a))
    if (e & 1) r = mulmod(r, a);
  return r;
}

#define AM_AVX2 __attribute__((target("avx2"))) inline
// x から連続する 32 byte（要素 8 個分）を読み書きする。表現の変換はここに閉じる（__m256i は may_alias）
template <typename E>
AM_AVX2 W load(const E* x) {
  static_assert(sizeof(E) == 4 && std::is_trivially_copyable_v<E>);
  return _mm256_loadu_si256(reinterpret_cast<const W*>(x));
}
template <typename E>
AM_AVX2 void put(E* x, W y) {
  static_assert(sizeof(E) == 4 && std::is_trivially_copyable_v<E>);
  _mm256_storeu_si256(reinterpret_cast<W*>(x), y);
}
AM_AVX2 W all(U x) { return _mm256_set1_epi32(static_cast<int>(x)); }
AM_AVX2 W high(W x) { return _mm256_srli_epi64(x, 32); }
AM_AVX2 W plus(W x, W y) { return _mm256_add_epi32(x, y); }
AM_AVX2 W minus(W x, W y) { return _mm256_sub_epi32(x, y); }
AM_AVX2 W add(W x, W y) {
  W s = plus(x, y);
  return _mm256_min_epu32(s, minus(s, all(2 * P)));
}
AM_AVX2 W sub(W x, W y) {
  W s = minus(x, y);
  return _mm256_min_epu32(s, plus(s, all(2 * P)));
}
AM_AVX2 W reduce(W a, W b) {
  W z = _mm256_mul_epu32(a, b);
  W q = _mm256_mul_epu32(z, all(PINV));
  return _mm256_sub_epi64(z, _mm256_mul_epu32(q, all(P)));
}
// (ab − ((ab·p^{-1}) mod 2^32)·p) / 2^32 + p。結果は (0, 2p)
AM_AVX2 W mont(W x, W y) { return plus(all(P), _mm256_blend_epi32(high(reduce(x, y)), reduce(high(x), high(y)), 0xaa)); }
template <bool inv>
AM_AVX2 void butterfly(W& x, W& y, W w) {
  if (!inv) y = mont(y, w);
  W d = sub(x, y);
  x = add(x, y);
  y = inv ? mont(d, w) : d;
}
// 各段は前の段に 1 つの根を掛けた列を後ろに足す（R 倍で保存）。必要な長さまでだけ伸ばす
template <bool inv>
AM_AVX2 const U* table(std::size_t n) {
  static std::vector<U> t{R1};
  while (t.size() < n) {
    const std::size_t m = t.size();
    U r = powmod(3, (P - 1) / (4 * m));  // 3 は 998244353 の原始根（ntt_primes.hpp の表と同じ）
    if (inv) r = powmod(r, P - 2);
    t.resize(2 * m);
    if (m < 8) {
      for (std::size_t j = 0; j < m; j++) t[m + j] = mulmod(t[j], r);
    } else {
      W w = all(mulmod(r, R1));
      for (std::size_t j = 0; j < m; j += 8) put(&t[m + j], mont(load(&t[j]), w));
    }
  }
  return t.data();
}
template <bool inv, int h>
AM_AVX2 void micro(W& u, W& v, const U* w) {
  W x, y, b;
  if constexpr (h == 4) {
    x = _mm256_permute2x128_si256(u, v, 0x20);
    y = _mm256_permute2x128_si256(u, v, 0x31);
    b = _mm256_set_m128i(_mm_set1_epi32(static_cast<int>(w[1])), _mm_set1_epi32(static_cast<int>(w[0])));
  } else if constexpr (h == 2) {
    x = _mm256_unpacklo_epi64(u, v);
    y = _mm256_unpackhi_epi64(u, v);
    b = _mm256_permutevar8x32_epi32(_mm256_broadcastsi128_si256(_mm_loadu_si128(reinterpret_cast<const __m128i*>(w))),
                                    _mm256_setr_epi32(0, 0, 2, 2, 1, 1, 3, 3));
  } else {
    auto a = _mm256_castsi256_ps(u), c = _mm256_castsi256_ps(v);
    x = _mm256_castps_si256(_mm256_shuffle_ps(a, c, 0x88));
    y = _mm256_castps_si256(_mm256_shuffle_ps(a, c, 0xdd));
    b = _mm256_permute4x64_epi64(load(w), 0xd8);
  }
  butterfly<inv>(x, y, b);
  if constexpr (h == 4) {
    u = _mm256_permute2x128_si256(x, y, 0x20);
    v = _mm256_permute2x128_si256(x, y, 0x31);
  } else if constexpr (h == 2) {
    u = _mm256_unpacklo_epi64(x, y);
    v = _mm256_unpackhi_epi64(x, y);
  } else {
    u = _mm256_unpacklo_epi32(x, y);
    v = _mm256_unpackhi_epi32(x, y);
  }
}
// 末端 3 段（半分の長さ 4・2・1）をレジスタ上でまとめて処理する
template <bool inv, typename E>
AM_AVX2 void leaves(E* a, std::size_t n, const U* w) {
  for (std::size_t i = 0; i < n; i += 16) {
    W x = load(&a[i]), y = load(&a[i + 8]);
    if (inv) {
      micro<inv, 1>(x, y, w + i / 2);
      micro<inv, 2>(x, y, w + i / 4);
      micro<inv, 4>(x, y, w + i / 8);
    } else {
      micro<inv, 4>(x, y, w + i / 8);
      micro<inv, 2>(x, y, w + i / 4);
      micro<inv, 1>(x, y, w + i / 2);
    }
    put(&a[i], x);
    put(&a[i + 8], y);
  }
}
// a は要素型 E（中身が 32 bit の値 1 個の modint）の長さ n（16 以上の 2 冪）の配列。位置は E の配列として
// 計算し、32 bit 値の列として読み書きするのは load・put（SIMD の 8 要素単位）だけ。
// 順変換の入力は [0, p)、逆変換の出力は [0, p)
template <bool inv, typename E>
AM_AVX2 void run(E* a, std::size_t n) {
  const U* w = table<inv>(n / 2);
  if (inv) leaves<inv, E>(a, n, w);
  for (std::size_t h = inv ? 8 : n / 2; h < n && h >= 8; h = inv ? h * 2 : h / 2) {
    for (std::size_t i = 0, k = 0; i < n; i += 2 * h, ++k) {
      W z = all(w[k]);
      for (std::size_t j = i; j < i + h; j += 8) {
        W x = load(&a[j]), y = load(&a[j + h]);
        butterfly<inv>(x, y, z);
        put(&a[j], x);
        put(&a[j + h], y);
      }
    }
  }
  if (!inv) leaves<inv, E>(a, n, w);
  if (inv) {
    // 点ごとの積で入った R^{-1} を戻し、1/n 倍する：x · (R²/n) · R^{-1} = x · R / n
    const U scale = mulmod(mulmod(R1, R1), powmod(static_cast<U>(n % P), P - 2));
    W s = all(scale);
    for (std::size_t i = 0; i < n; i += 8) {
      W x = mont(load(&a[i]), s);
      put(&a[i], _mm256_min_epu32(x, minus(x, all(P))));
    }
  }
}
template <typename E>
AM_AVX2 void pointwise(E* a, const E* b, std::size_t n) {
  for (std::size_t i = 0; i < n; i += 8) put(&a[i], mont(load(&a[i]), load(&b[i])));
}
#undef AM_AVX2

inline bool cpu_has_avx2() {
  static const bool ok = __builtin_cpu_supports("avx2");
  return ok;
}
inline constexpr bool compiled = true;
#else
inline constexpr bool compiled = false;
inline bool cpu_has_avx2() { return false; }
#endif

}  // namespace ntt_avx2
}  // namespace amentorimaru
// END cpp/include/math/ntt_avx2.hpp
