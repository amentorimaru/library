#undef NDEBUG
#include "../../cpp/include/array/array.hpp"

#include <algorithm>
#include <climits>
#include <cmath>
#include <cassert>
#include <cstdio>
#include <map>
#include <random>
#include <set>
#include <string>
#include <vector>

#include "../../cpp/include/array/prefix_sum.hpp"
#include "../../cpp/include/search/binary_search.hpp"

namespace A = amentorimaru;

int main() {
  std::mt19937 mt(7);
  auto rnd = [&](int lo, int hi) { return lo + static_cast<int>(mt() % static_cast<unsigned>(hi - lo + 1)); };
  {  // ARR-01（guide の例）
    std::vector<long long> v = {100, -5, 100, 42};
    A::Compress<long long> c(v);
    assert((c.compress(v) == std::vector<int>{2, 0, 2, 1}));
    assert((c.xs == std::vector<long long>{-5, 42, 100}) && c[1] == 42 && c.size() == 3);
    assert(c.lower(-100) == 0 && c.lower(42) == 1 && c.lower(43) == 2 && c.lower(1000) == 3);
    A::Compress<int> e(std::vector<int>{});
    assert(e.size() == 0 && e.lower(5) == 0);
  }
  for (int it = 0; it < 2000; it++) {
    int n = rnd(0, 12);
    std::vector<int> v(static_cast<std::size_t>(n));
    for (auto& x : v) x = rnd(-4, 4);
    // ARR-02
    auto u = v;
    A::sort_unique(u);
    std::set<int> s(v.begin(), v.end());
    assert(u == std::vector<int>(s.begin(), s.end()));
    // ARR-03 安定
    auto id = A::argsort(v);
    for (std::size_t i = 1; i < id.size(); i++) {
      int a = id[i - 1], b = id[i];
      assert(v[size_t(a)] < v[size_t(b)] || (v[size_t(a)] == v[size_t(b)] && a < b));
    }
    auto idg = A::argsort(v, std::greater<int>());
    for (std::size_t i = 1; i < idg.size(); i++) assert(v[size_t(idg[i - 1])] >= v[size_t(idg[i])]);
    // ARR-05
    std::vector<int> p(static_cast<std::size_t>(n));
    for (int i = 0; i < n; i++) p[size_t(i)] = i;
    std::shuffle(p.begin(), p.end(), mt);
    auto q = A::inverse_permutation(p);
    for (int i = 0; i < n; i++) assert(q[size_t(p[size_t(i)])] == i);
    // ARR-08
    long long inv = 0;
    for (int i = 0; i < n; i++)
      for (int j = i + 1; j < n; j++) inv += v[size_t(i)] > v[size_t(j)];
    assert(A::inversion_count(v) == inv);
    // ARR-09
    auto r = A::run_length(v);
    for (std::size_t i = 1; i < r.size(); i++) assert(r[i - 1].first != r[i].first);
    assert(A::run_length_decode(r) == v);
    // ARR-10
    auto f = A::frequency(v);
    std::map<int, long long> rf;
    for (int x : v) rf[x]++;
    assert(f.size() == rf.size());
    for (auto [k, c] : rf) assert(*f.find(k) == c);
    // ARR-11
    int m = 0;
    while (s.count(m)) m++;
    assert(A::mex(v) == m);
  }
  {
    auto r = A::run_length(std::string("aaabccdd"));
    assert(r.size() == 4 && r[0] == std::make_pair('a', 3LL) && r[2] == std::make_pair('c', 2LL));
    assert(A::run_length_decode<std::string>(r) == "aaabccdd");
    assert(A::mex(std::vector<int>{}) == 0 && A::mex(std::vector<long long>{1, 0, 2, 5}) == 3);
    assert((A::frequency_dense(std::vector<int>{0, 2, 2}, 4) == std::vector<long long>{1, 0, 2, 0}));
    assert(A::inversion_count(std::vector<int>{3, 1, 2}) == 2);
  }
  // SUM-01 / SUM-02 / SUM-04 / SUM-05
  {
    A::PrefixSum<long long> s(std::vector<int>{3, 1, 4, 1});
    assert((s.data == std::vector<long long>{0, 3, 4, 8, 9}) && s.sum(1, 3) == 5 && s.sum(2, 2) == 0);
  }
  for (int it = 0; it < 300; it++) {
    int h = rnd(0, 6), w = h ? rnd(0, 6) : 0;
    std::vector<std::vector<int>> g(static_cast<size_t>(h), std::vector<int>(static_cast<size_t>(w)));
    for (auto& row : g)
      for (auto& x : row) x = rnd(-9, 9);
    A::PrefixSum2D<long long> s(g);
    A::Imos2D<long long> im(h, w);
    std::vector<std::vector<long long>> naive(static_cast<size_t>(h), std::vector<long long>(static_cast<size_t>(w)));
    A::Imos<long long> im1(w);
    std::vector<long long> naive1(static_cast<size_t>(w));
    for (int k = 0; k < 10; k++) {
      int r0 = rnd(0, h), r1 = rnd(r0, h), c0 = rnd(0, w), c1 = rnd(c0, w);
      long long e = 0;
      for (int i = r0; i < r1; i++)
        for (int j = c0; j < c1; j++) e += g[size_t(i)][size_t(j)];
      assert(s.sum(r0, c0, r1, c1) == e);
      int x = rnd(-5, 5);
      im.add(r0, c0, r1, c1, x);
      for (int i = r0; i < r1; i++)
        for (int j = c0; j < c1; j++) naive[size_t(i)][size_t(j)] += x;
      im1.add(c0, c1, x);
      for (int j = c0; j < c1; j++) naive1[size_t(j)] += x;
    }
    assert(im.build() == naive && im1.build() == naive1);
  }
  // SEARCH-01（guide の例）
  auto sticks = [](long long x) { return 8 / x + 5 / x >= 3; };
  assert(A::bin_search(1LL, 9LL, sticks) == 4);
  for (int it = 0; it < 2000; it++) {
    long long t = rnd(-50, 50);
    // 下に ok：x <= t が真
    assert(A::bin_search(-100LL, 101LL, [&](long long x) { return x <= t; }) == t);
    // 上に ok：x >= t が真
    assert(A::bin_search(100LL, -101LL, [&](long long x) { return x >= t; }) == t);
  }
  assert(A::bin_search(LLONG_MIN, LLONG_MAX, [](long long x) { return x < 12345; }) == 12344);
  assert(A::bin_search(LLONG_MAX, LLONG_MIN, [](long long x) { return x > -7; }) == -6);
  assert(A::bin_search(0ULL, ~0ULL, [](unsigned long long x) { return x <= (1ULL << 63); }) == (1ULL << 63));
  assert(A::bin_search(3, 4, [](int) -> bool { assert(false); return true; }) == 3);
  // SEARCH-02
  double r2 = A::bin_search_real(0.0, 2.0, [](double x) { return x * x <= 2; });
  assert(std::abs(r2 - std::sqrt(2.0)) < 1e-12 && r2 * r2 <= 2);
  std::puts("array: ok");
}
