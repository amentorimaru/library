// Coefficient identities, independent of NTT and Newton iteration.
V<T> reference(int op, V<T> f, size_t n) {
  f.resize(n);
  V<T> g(n);
  if (!n) return g;
  if (op == 1) g[0] = T(1) / f[0];
  if (op == 3) g[0] = 1;
  for (size_t i = 1; i < n; i++) {
    T s = 0;
    for (size_t j = 1; j <= i; j++) {
      if (op == 1) s += f[j] * g[i - j];
      if (op == 2 && j < i) s += T(j) * g[j] * f[i - j];
      if (op == 3) s += T(j) * f[j] * g[i - j];
    }
    if (op == 1) g[i] = -g[0] * s;
    if (op == 2) g[i] = f[i] - s / T(i);
    if (op == 3) g[i] = s / T(i);
  }
  return g;
}
int main() {
  std::mt19937 mt(123456);
  const size_t edges[] = {0,  1,  2,  3,  4,  5,  7,   8,   9,   15,  16,  17,  31,  32,  33, 40,
                          41, 60, 61, 63, 64, 65, 127, 128, 129, 255, 256, 257, 511, 512, 513};
  unsigned count = 0;
  for (size_t t = 0; t < 400; t++) {
    size_t n = t < std::size(edges) * 4 ? edges[t / 4] : mt() % 220;
    size_t m = t % 4 == 0 ? n : mt() % 257;
    LL x(n), y(m);
    for (auto v : {&x, &y})
      for (auto& c : *v) {
        c = static_cast<long long>(mt()) - 2147483648LL;
        if (t % 4 == 0) c = -1;
        if (t % 4 == 1) c = 0;
      }
    if (n && m && t % 4 == 2) {
      x[0] = std::numeric_limits<long long>::min();
      y[m - 1] = std::numeric_limits<long long>::max();
    }
    V<T> a(x.begin(), x.end()), b(y.begin(), y.end()), expect(n && m ? n + m - 1 : 0);
    for (size_t i = 0; i < n; i++)
      for (size_t j = 0; j < m; j++) expect[i + j] += a[i] * b[j];
    auto ll = ints(x, y);
    if (calc(0, a, b, n) != expect || ll.size() != expect.size())
      throw std::runtime_error("convolution size/value");
    for (size_t i = 0; i < ll.size(); i++)
      if (ll[i] != expect[i].val()) throw std::runtime_error("integer convolution");
    count += 2;
    for (int op = 1; op <= 3; op++) {
      auto f = a;
      if (t % 5 == 0) f.resize(m);
      if (t % 5 == 1 || MODE == 6) {
        std::fill(f.begin(), f.end(), T());
        for (size_t j = 0; j < 10 && j < f.size(); j++) f[mt() % f.size()] = mt();
      }
      if (f.empty() && op != 3) f.resize(1);
      if (!f.empty()) f[0] = op == 1 ? T(mt() % 998244352 + 1) : T(3 - op);
      if (calc(op, f, {}, n) != reference(op, f, n))
        throw std::runtime_error("fps op=" + std::to_string(op) + " case=" + std::to_string(t));
      ++count;
    }
  }
  std::cout << "mode " << MODE << " passed " << count << " cases\n";
}
