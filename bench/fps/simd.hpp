// Experimental AVX2 transform for products only, modulus 998244353.
// Frequencies use internal order, residues in [0,2p). Never use modint
// operators on that representation. All products below 4p^2 < p*2^32.
#pragma once
#include <immintrin.h>
namespace lanes {
using W = __m256i;
using U = uint32_t;
constexpr U p = 998244353, R = (uint64_t(1) << 32) % p;
constexpr U pinv = []() {
  U x = 1;
  for (int i = 0; i < 5; i++) x *= 2 - p * x;
  return x;
}();
static_assert(pinv * p == 1 && p < (1u << 30) && T::mod() == p && sizeof(T) == 4 &&
              std::is_trivially_copyable_v<T>);
inline W load(const void* x) { return _mm256_loadu_si256((const W*)x); }
inline void put(void* x, W y) { _mm256_storeu_si256((W*)x, y); }
inline W all(U x) { return _mm256_set1_epi32(int(x)); }
inline W high(W x) { return _mm256_srli_epi64(x, 32); }
inline W plus(W x, W y) { return _mm256_add_epi32(x, y); }
inline W minus(W x, W y) { return _mm256_sub_epi32(x, y); }
inline W add(W x, W y) {
  W s = plus(x, y);
  return _mm256_min_epu32(s, minus(s, all(2 * p)));
}
inline W sub(W x, W y) {
  W s = minus(x, y);
  return _mm256_min_epu32(s, plus(s, all(2 * p)));
}
// (ab - ((ab/p) mod 2^32)*p) / 2^32 + p
inline W mont(W x, W y) {
  auto reduce = [](W a, W b) {
    W z = _mm256_mul_epu32(a, b);
    W q = _mm256_mul_epu32(z, all(pinv));
    return _mm256_sub_epi64(z, _mm256_mul_epu32(q, all(p)));
  };
  return plus(all(p), _mm256_blend_epi32(high(reduce(x, y)), reduce(high(x), high(y)), 0xaa));
}
template <bool inv>
inline void butterfly(W& x, W& y, W w) {
  if (!inv) y = mont(y, w);
  W d = sub(x, y);
  x = add(x, y);
  y = inv ? mont(d, w) : d;
}
// Each new level appends the previous level multiplied by a single root.
template <bool inv>
const U* table(size_t n) {
  static std::vector<U> t{R};
  t.reserve(n);
  while (t.size() < n) {
    size_t m = t.size();
    auto r = T(3).pow((p - 1) / (4 * m));
    if (inv) r = r.inv();
    t.resize(2 * m);
    if (m < 8) {
      for (size_t j = 0; j < m; j++) t[m + j] = (T(t[j]) * r).val();
    } else {
      W w = all((r * T(R)).val());
      for (size_t j = 0; j < m; j += 8) put(&t[m + j], mont(load(&t[j]), w));
    }
  }
  return t.data();
}
template <bool inv, int h>
inline void micro(W& u, W& v, const U* w) {
  W x, y, b;
  if constexpr (h == 4) {
    x = _mm256_permute2x128_si256(u, v, 0x20);
    y = _mm256_permute2x128_si256(u, v, 0x31);
    b = _mm256_set_m128i(_mm_set1_epi32(w[1]), _mm_set1_epi32(w[0]));
  } else if constexpr (h == 2) {
    x = _mm256_unpacklo_epi64(u, v);
    y = _mm256_unpackhi_epi64(u, v);
    b = _mm256_permutevar8x32_epi32(_mm256_broadcastsi128_si256(_mm_loadu_si128((const __m128i*)w)),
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
template <bool inv>
void run(Poly& a) {
  size_t n = a.size();
  const U* w = table<inv>(n / 2);
  auto leaves = [&]() {
    for (size_t i = 0; i < n; i += 16) {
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
  };
  if (inv) leaves();
  for (size_t h = inv ? 8 : n / 2; h < n && h >= 8; h = inv ? h * 2 : h / 2) {
    for (size_t i = 0, k = 0; i < n; i += 2 * h, ++k) {
      W z = all(w[k]);
      for (size_t j = i; j < i + h; j += 8) {
        W x = load(&a[j]), y = load(&a[j + h]);
        butterfly<inv>(x, y, z);
        put(&a[j], x);
        put(&a[j + h], y);
      }
    }
  }
  if (!inv) leaves();
  // Pointwise mont() introduced R^-1. Restore normal form and scale by 1/n.
  if (inv) {
    W scale = all((T(R) * T(R) / T(n)).val());
    for (size_t i = 0; i < n; i += 8) {
      W x = mont(load(&a[i]), scale);
      put(&a[i], _mm256_min_epu32(x, minus(x, all(p))));
    }
  }
}
}  // namespace lanes
void transform(Poly& a, bool inv) {
  if (a.size() < 16)
    am::ntt(a, inv);
  else if (inv)
    lanes::run<true>(a);
  else
    lanes::run<false>(a);
}
void multiply(Poly& a, const Poly& b) {
  if (a.size() < 16) {
    for (size_t i = 0; i < a.size(); i++) a[i] *= b[i];
    return;
  }
  for (size_t i = 0; i < a.size(); i += 8)
    lanes::put(&a[i], lanes::mont(lanes::load(&a[i]), lanes::load(&b[i])));
}
