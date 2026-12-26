// Same private representation as simd.hpp, no ISA intrinsics.
#pragma once
namespace scalar {
using U = uint32_t;
constexpr U p = 998244353, R = (uint64_t(1) << 32) % p, neg_inv = p - 2;
static_assert(p * neg_inv == UINT32_MAX);
inline U mont(U a, U b) {
  uint64_t z = uint64_t(a) * b;
  return U((z + uint64_t(U(z) * neg_inv) * p) >> 32);
}
template <bool inv>
void run(Poly& a) {
  const size_t n = a.size();
  static std::vector<U> w{R};
  w.reserve(n / 2);
  while (w.size() < n / 2) {
    size_t m = w.size();
    auto r = T(3).pow((p - 1) / (4 * m));
    if (inv) r = r.inv();
    U root = (r * T(R)).val();
    w.resize(2 * m);
    for (size_t i = 0; i < m; ++i) w[i + m] = mont(w[i], root);
  }
  for (size_t h = inv ? 1 : n / 2; h < n && h; h = inv ? h * 2 : h / 2) {
    for (size_t i = 0, k = 0; i < n; i += 2 * h, ++k) {
      U z = w[k];
      for (size_t j = i; j < i + h; j++) {
        U x = a[j].v, y = a[j + h].v;
        if (!inv) y = mont(y, z);
        U s = x + y, d = x - y;
        a[j].v = std::min(s, s - 2 * p);
        d = std::min(d, d + 2 * p);
        a[j + h].v = inv ? mont(d, z) : d;
      }
    }
  }
  if (inv) {
    U scale = (T(R) * T(R) / T(n)).val();
    for (auto& x : a) {
      U v = mont(x.v, scale);
      x.v = std::min(v, v - p);
    }
  }
}
}  // namespace scalar
void transform(Poly& a, bool inv) {
  if (inv)
    scalar::run<true>(a);
  else
    scalar::run<false>(a);
}
void multiply(Poly& a, const Poly& b) {
  for (size_t i = 0; i < a.size(); i++) a[i].v = scalar::mont(a[i].v, b[i].v);
}
