#undef NDEBUG
#include "../../cpp/include/testing/testing.hpp"

#include <algorithm>
#include <cmath>
#include <string>
#include <cassert>
#include <cstdio>
#include <set>
#include <vector>

#include "../../cpp/include/graph/dsu.hpp"
#include "../../cpp/include/graph/graph.hpp"

namespace T = amentorimaru::testing;

int main() {
  {  // TEST-01 / 02：わざと誤った高速解の反例を見つけ、seed から再現する
    auto gen = [](T::Rng& rng) {
      std::vector<int> v(static_cast<size_t>(T::uniform_int(rng, 0, 6)));
      for (auto& x : v) x = T::uniform_int(rng, -3, 3);
      return v;
    };
    auto naive = [](const std::vector<int>& v) {
      int b = 0;
      for (size_t i = 0; i < v.size(); i++) {
        int s = 0;
        for (size_t j = i; j < v.size(); j++) s += v[j], b = std::max(b, s);
      }
      return b;
    };
    auto wrong = [](const std::vector<int>& v) {  // 負の要素で区切るだけ（誤り）
      int b = 0, s = 0;
      for (int x : v) s = x < 0 ? 0 : s + x, b = std::max(b, s);
      return b;
    };
    auto ce = T::find_counterexample(gen, naive, wrong, 1000);
    assert(ce && T::gen_with_seed(gen, ce->first) == ce->second);
    assert(!T::find_counterexample(gen, naive, naive, 200));
    // TEST-03
    auto fails = [&](const std::vector<int>& v) { return naive(v) != wrong(v); };
    auto small = T::shrink(ce->second, fails);
    assert(fails(small) && small.size() <= ce->second.size());
    for (size_t i = 0; i < small.size(); i++) {
      auto v = small;
      v.erase(v.begin() + static_cast<long>(i));
      assert(!fails(v));  // 1 要素消すと通る（局所最小）
    }
  }
  T::Rng rng(1);
  for (int it = 0; it < 300; it++) {
    int n = T::uniform_int(rng, 1, 12);
    // TEST-04
    auto tr = T::random_tree(n, rng);
    amentorimaru::DSU d(n);
    for (auto [a, b] : tr) assert(!d.same(a, b)), d.merge(a, b);
    assert(int(tr.size()) == n - 1 && d.count() == 1);
    // TEST-05
    long long m = T::uniform_int(rng, n - 1, n * (n - 1) / 2);
    auto g = T::random_connected_graph(n, m, rng);
    std::set<std::pair<int, int>> es;
    amentorimaru::DSU d2(n);
    for (auto [a, b] : g) {
      assert(a != b && 0 <= a && a < n && 0 <= b && b < n);
      assert(es.insert({std::min(a, b), std::max(a, b)}).second);
      d2.merge(a, b);
    }
    assert(int(g.size()) == m && d2.count() == 1);
    // TEST-06
    long long k = T::uniform_int(rng, 0, n * (n - 1) / 2);
    auto dag = T::random_dag(n, k, rng);
    amentorimaru::Graph<long long> dg(n);
    std::set<std::pair<int, int>> de;
    for (auto [a, b] : dag) dg.add_edge(a, b), assert(de.insert({a, b}).second && a != b);
    assert(int(dag.size()) == k && amentorimaru::topological_sort(dg));
  }
  // TEST-07
  auto s = T::random_string(1000, "ab", rng);
  assert(s.size() == 1000 && std::count(s.begin(), s.end(), 'a') + std::count(s.begin(), s.end(), 'b') == 1000);
  assert(s.find('a') != std::string::npos && s.find('b') != std::string::npos);
  // TEST-08
  assert(T::approx_equal(1.0, 1.0 + 1e-10, 1e-9, 0) && !T::approx_equal(1.0, 1.1, 1e-9, 1e-9));
  assert(T::approx_equal(1e12, 1e12 + 1, 1e-9, 1e-9) && !T::approx_equal(0.0, 1e-6, 1e-9, 1e-3));
  assert(!T::approx_equal(std::nan(""), 0, 1, 1) && T::approx_equal(INFINITY, INFINITY, 0, 0));
  // TEST-09
  volatile long long sink = 0;
  double ms = T::benchmark_ms([&] {
    for (int i = 0; i < 100000; i++) sink = sink + i;
  });
  assert(ms >= 0);
  // 同じ seed なら環境によらず同じ列（mt19937_64 の規格値：10000 番目は 9981545732273789042）
  T::Rng r0;
  r0.discard(9999);
  assert(r0() == 9981545732273789042ULL);
  std::puts("testing: ok");
}
