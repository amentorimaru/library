// The sparse Library Checker cases have at most 10 terms including the constant.
// Accumulate 10 products of canonical residues before reducing.
#pragma once
V<T> sparse(int op, const V<T>& f, size_t n) {
  if (!n) return {};
  constexpr uint64_t p = 998244353;
  static_assert((p - 1) * (p - 1) <= UINT64_MAX / 10);
  V<std::pair<size_t, unsigned>> terms;
  for (size_t i = 1; i < std::min(n, f.size()); i++)
    if (f[i] != T(0)) {
      if (terms.size() == 10) throw std::invalid_argument("too many nonconstant terms");
      terms.emplace_back(i, (op == 3 ? T(i) * f[i] : f[i]).val());
    }
  V<T> a(n);
  if (op == 1) a[0] = f[0].inv();
  if (op == 3) a[0] = 1;
  V<T> iv;
  if (op != 1) iv = inverses(n);
  for (size_t i = 1; i < n; i++) {
    uint64_t s = 0;
    for (auto [j, c] : terms) {
      if (j > i) break;
      s += uint64_t(c) * a[i - j].val();
    }
    const T t = T(s % p);
    if (op == 1) a[i] = -a[0] * t;
    if (op == 2) a[i] = (i < f.size() ? T(i) * f[i] : T(0)) - t;  // x(log f)'
    if (op == 3) a[i] = t * iv[i];
  }
  if (op == 2)
    for (size_t i = 1; i < n; i++) a[i] *= iv[i];
  return a;
}
