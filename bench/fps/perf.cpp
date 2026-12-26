// Local benchmark only. Build with measure.py, see guide/fps-performance.md.
#include <algorithm>
#include <cstdint>
#include <type_traits>
#include <vector>
#include <atcoder/convolution>
#include <chrono>
#include <stdexcept>
#include <limits>
#include <random>
#include <fstream>
#include <iostream>
#include <sys/resource.h>
#include "math/fps.hpp"
namespace am = amentorimaru;
using A = atcoder::modint998244353;
using M = am::modint998244353;
template <class T>
using V = std::vector<T>;
using LL = V<long long>;
namespace amentorimaru {
template <>
V<A> poly_mul<A>(const V<A>& a, const V<A>& b) {
  return atcoder::convolution(a, b);
}
}  // namespace amentorimaru
using T = std::conditional_t<(MODE == 1 || MODE == 3), A, M>;
#if MODE >= 2
#include "prototype.hpp"
#endif
#if MODE == 6
#include "sparse.hpp"
#endif
#if MODE == 5
namespace amentorimaru {
template <>
V<M> poly_mul<M>(const V<M>& a, const V<M>& b) {
  return ::full(a, b);
}
}  // namespace amentorimaru
#endif
V<T> calc(int op, const V<T>& a, const V<T>& b, size_t n) {
#if MODE == 6
  if (op) return sparse(op, a, n);
  return full(a, b);
#elif MODE >= 2 && MODE != 5
  return trial(op, a, b, n);
#else
  if (!op) return am::poly_mul(a, b);
  if (op == 1) return am::fps_inv(a, n);
  if (op == 2) return am::fps_log(a, n);
  return am::fps_exp(a, n);
#endif
}
LL ints(const LL& a, const LL& b) {
#if MODE == 1
  return atcoder::convolution(a, b);
#elif MODE == 0
  return am::convolution_ntt(a, b);
#else
  return trial_ll(a, b);
#endif
}
template <class U>
unsigned value(U x) {
  return x.val();
}
unsigned value(long long x) { return unsigned(x); }
template <class F>
int run(F f, const char* file, bool save, int repeat) {
  for (int i = 0; i < repeat; i++) {
    auto t = std::chrono::steady_clock::now();
    auto w = f();
    double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count();
    rusage u{};
    getrusage(RUSAGE_SELF, &u);
    std::cout << ms << " " << u.ru_maxrss << "\n";
    unsigned buf[4096];
    static_assert(sizeof(unsigned) == 4);
    std::fstream out(file, std::ios::binary | ((save && i == 0) ? std::ios::out : std::ios::in));
    for (size_t j = 0; j < w.size(); j += 4096) {
      size_t k = std::min<size_t>(4096, w.size() - j);
      if (save && i == 0) {
        for (size_t h = 0; h < k; h++) buf[h] = value(w[j + h]);
        out.write((char*)buf, k * 4);
      } else {
        if (!out.read((char*)buf, k * 4)) return 3;
        for (size_t h = 0; h < k; h++)
          if (buf[h] != value(w[j + h])) {
            std::cerr << "mismatch " << j + h << " " << buf[h] << " vs " << value(w[j + h]) << std::endl;
            return 2;
          }
      }
      if (!out) return 3;
    }
    if (!(save && i == 0) && out.peek() != EOF) return 4;
  }
  return 0;
}
// Verify the shared reference once, outside both timings. These identities
// determine the answer uniquely for n < p given the prescribed constant term.
void verify_fps(int op, const V<T>& f, const char* file) {
  const size_t n = f.size();
  V<A> x(n), y(n);
  std::ifstream in(file, std::ios::binary);
  for (size_t i = 0; i < n; ++i) {
    unsigned v;
    if (!in.read(reinterpret_cast<char*>(&v), sizeof v) || v >= 998244353)
      throw std::runtime_error("invalid reference");
    x[i] = f[i].val();
    y[i] = v;
  }
  if (in.peek() != EOF || (op == 2 && y[0] != 0) || (op == 3 && y[0] != 1))
    throw std::runtime_error("FPS length/constant term");
  auto derivative = [](V<A> a) {
    for (size_t i = 0; i < a.size(); ++i) a[i] *= A(i);
    return a;
  };
  V<A> lhs, rhs(n);
  if (op == 1) {
    lhs = atcoder::convolution(x, y);
    rhs[0] = 1;
  } else if (op == 2) {
    lhs = atcoder::convolution(x, derivative(y));
    rhs = derivative(x);
  } else {
    lhs = atcoder::convolution(derivative(x), y);
    rhs = derivative(y);
  }
  lhs.resize(n);
  if (lhs != rhs) throw std::runtime_error("FPS identity failed");
}

#ifdef SELFTEST
#include "selftest.hpp"
#else
int main(int argc, char** argv) {
  if (argc < 5 || argc > 6) return 1;
  int op = std::stoi(argv[1]), n = std::stoi(argv[2]), rep = std::stoi(argv[4]);
  std::mt19937 mt(47);
  const int k = op / 10;
  op %= 10;
  if (rep < 1 || n < 1 || n > (1 << 22) || op < 0 || op > 4 || k < 0 || k > 10 || (k && k >= n) ||
      (k && (!op || op == 4)))
    return 1;
  if (op == 4) {
    LL a(n), b(n);
    for (auto v : {&a, &b})
      for (auto& x : *v) x = mt() % 998244353;
    return run([&] { return ints(a, b); }, argv[3], argc > 5, rep);
  }
  V<T> a(n), b(op ? 0 : n);
  for (auto v : {&a, &b})
    for (auto& x : *v) x = mt() % 998244353;
  if (op == 1) a[0] = 17;
  if (op == 2) a[0] = 1;
  if (op == 3) a[0] = 0;
  if (k) {
    std::fill(a.begin() + 1, a.end(), T(0));
    for (int j = 0; j < k - (op != 3); ++j) a[1 + size_t(j) * (n - 1) / k] = 1 + mt() % 998244352;
  }
  int status = run([&] { return calc(op, a, b, n); }, argv[3], argc > 5, rep);
  if (!status && op && argc > 5) verify_fps(op, a, argv[3]);
  return status;
}
#endif
