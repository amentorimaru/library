// 998244353 only, fixed transform size <= 2^23. Benchmark inputs satisfy FPS preconditions.
#pragma once
using Poly = V<T>;
#if MODE == 4 || MODE == 5
#include "simd.hpp"
#elif MODE == 7
#include "portable.hpp"
#else
void transform(Poly& a, bool inverse) {
#if MODE == 2 || MODE == 6
  am::ntt(a, inverse);
#else
  if (inverse) {
    atcoder::internal::butterfly_inv(a);
    const T scale = T(a.size()).inv();
    for (auto& x : a) x *= scale;
  } else
    atcoder::internal::butterfly(a);
#endif
}
void multiply(Poly& x, const Poly& y) {
  for (size_t i = 0; i < x.size(); i++) x[i] *= y[i];
}
#endif
void product_back(Poly& x, const Poly& y) {
  multiply(x, y);
  transform(x, true);
}
Poly cut(const Poly& a, size_t n) {
  Poly b(n);
  std::copy_n(a.begin(), std::min(a.size(), n), b.begin());
  return b;
}
Poly full(const Poly& a, const Poly& b) {
  if (a.empty() || b.empty()) return {};
  size_t n = a.size() + b.size() - 1, L = 1;
  while (L < n) L *= 2;
  auto f = cut(a, L), g = cut(b, L);
  transform(f, false);
  transform(g, false);
  product_back(f, g);
  f.resize(n);
  return f;
}
// If h=f^{-1} mod x^m, the high half of (f*h mod (x^{2m}-1)) is exact.
void extend(const Poly& f, Poly& h) {
  const size_t m = h.size(), l = 2 * m;
  auto a = cut(f, l), b = cut(h, l);
  transform(a, false);
  transform(b, false);
  product_back(a, b);
  std::fill_n(a.begin(), m, T(0));
  transform(a, false);
  product_back(a, b);
  h.resize(l);
  for (size_t i = m; i < l; i++) h[i] = -a[i];
}
Poly reciprocal(const Poly& f, size_t n) {
  if (!n) return {};
  Poly g{f[0].inv()};
  while (g.size() < n) extend(f, g);
  g.resize(n);
  return g;
}
Poly inverses(size_t n) {
  Poly v(n);
  if (n > 1) v[1] = 1;
  for (unsigned i = 2; i < n; i++) v[i] = -T(T::mod() / i) * v[T::mod() % i];
  return v;
}
Poly logarithm(const Poly& f, size_t n) {
  if (n < 2) return Poly(n);
  auto d = am::fps_derivative(cut(f, n));
  auto r = full(d, reciprocal(f, n - 1));
  r.resize(n);
  auto iv = inverses(n);
  for (size_t i = n - 1; i > 0; i--) r[i] = r[i - 1] * iv[i];
  r[0] = 0;
  return r;
}
// x*f'*g - x*g' vanishes below degree m. Recover the high correction to log(g).
Poly exponential(const Poly& f, size_t n) {
  if (!n) return {};
  Poly g{1}, h{1};
  auto iv = inverses(n);
  for (size_t m = 1; m < n; m *= 2) {
    if (m > 1) extend(g, h);
    size_t l = 2 * m, end = std::min(l, n);
    auto G = cut(g, l), H = cut(h, l);
    transform(G, false);
    transform(H, false);
    Poly a(l);
    for (size_t i = 1; i < std::min(end, f.size()); i++) a[i] = T(i) * f[i];
    transform(a, false);
    product_back(a, G);
    std::fill_n(a.begin(), m, T(0));
    transform(a, false);
    product_back(a, H);
    std::fill_n(a.begin(), m, T(0));
    for (size_t i = m; i < end; i++) a[i] *= iv[i];
    transform(a, false);
    product_back(a, G);
    g.insert(g.end(), a.begin() + m, a.begin() + end);
  }
  return g;
}
Poly trial(int op, const Poly& a, const Poly& b, size_t n) {
  if (!op) return full(a, b);
  if (op == 1) return reciprocal(a, n);
  if (op == 2) return logarithm(a, n);
  return exponential(a, n);
}
LL trial_ll(const LL& a, const LL& b) {
  if (a.empty() || b.empty()) return {};
  size_t n = a.size() + b.size() - 1, L = 1;
  while (L < n) L *= 2;
  Poly x(L);
  std::copy(a.begin(), a.end(), x.begin());
  {
    Poly y(L);
    std::copy(b.begin(), b.end(), y.begin());
    transform(x, false);
    transform(y, false);
    product_back(x, y);
  }
  LL v;
  v.reserve(n);
  for (size_t i = 0; i < n; i++) v.push_back(x[i].val());
  return v;
}
