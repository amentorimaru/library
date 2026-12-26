#define PROBLEM "https://judge.yosupo.jp/problem/static_range_inversions_query"
#include <algorithm>
#include <cstdio>
#include <vector>

#include "../../cpp/include/data_structure/fenwick.hpp"
#include "../../cpp/include/other/offline.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<int> a(static_cast<std::size_t>(n));
  for (auto& x : a) if (std::scanf("%d", &x) != 1) return 1;
  std::vector<int> v(a);
  std::sort(v.begin(), v.end());
  v.erase(std::unique(v.begin(), v.end()), v.end());
  for (auto& x : a) x = static_cast<int>(std::lower_bound(v.begin(), v.end(), x) - v.begin());
  const int m = static_cast<int>(v.size());
  amentorimaru::Mo mo(n);
  for (int i = 0; i < q; i++) {
    int l, r;
    if (std::scanf("%d %d", &l, &r) != 2) return 1;
    mo.add(l, r);
  }
  amentorimaru::Fenwick<int> f(m);
  long long inv = 0;
  int cnt = 0;
  std::vector<long long> ans(static_cast<std::size_t>(q));
  auto at = [&](int i) { return a[static_cast<std::size_t>(i)]; };
  mo.run([&](int i) { inv += f.sum(0, at(i)); f.add(at(i), 1); cnt++; },
         [&](int i) { inv += f.sum(at(i) + 1, m); f.add(at(i), 1); cnt++; },
         [&](int i) { f.add(at(i), -1); cnt--; inv -= f.sum(0, at(i)); },
         [&](int i) { f.add(at(i), -1); cnt--; inv -= f.sum(at(i) + 1, m); },
         [&](int qi) { ans[static_cast<std::size_t>(qi)] = inv; });
  for (long long x : ans) std::printf("%lld\n", x);
}
