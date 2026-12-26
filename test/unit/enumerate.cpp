#undef NDEBUG
#include "../../cpp/include/bit/enumerate.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <numeric>
#include <set>
#include <vector>

namespace A = amentorimaru;
using u64 = std::uint64_t;

int main() {
  {  // BIT-01 / BIT-02（guide の例）
    std::vector<int> b;
    A::for_each_bit(0b1010, [&](int i) { b.push_back(i); });
    assert((b == std::vector<int>{1, 3}));
    std::vector<u64> s;
    A::for_each_submask(0b1010, [&](u64 m) { s.push_back(m); });
    assert((s == std::vector<u64>{0b1010, 0b1000, 0b0010, 0}));
    s.clear();
    A::for_each_submask(0, [&](u64 m) { s.push_back(m); });
    assert(s.size() == 1);
    b.clear();
    A::for_each_bit(1ULL << 63, [&](int i) { b.push_back(i); });
    assert((b == std::vector<int>{63}));
  }
  for (int n = 0; n <= 8; n++) {
    // BIT-03
    for (int k = 0; k <= n; k++) {
      std::vector<u64> got, exp;
      A::for_each_k_subset(n, k, [&](u64 m) { got.push_back(m); });
      for (u64 m = 0; m < (1ULL << n); m++)
        if (__builtin_popcountll(m) == k) exp.push_back(m);
      assert(got == exp);
    }
    // BIT-04
    for (u64 mask = 0; mask < (1ULL << n); mask++) {
      std::vector<u64> got, exp;
      A::for_each_supermask(mask, n, [&](u64 m) { got.push_back(m); });
      for (u64 m = 0; m < (1ULL << n); m++)
        if ((m & mask) == mask) exp.push_back(m);
      assert(got == exp);
    }
    // BIT-05
    auto g = A::gray_code(n);
    assert(g.size() == (1ULL << n) && g[0] == 0 && std::set<u64>(g.begin(), g.end()).size() == g.size());
    for (size_t i = 1; i < g.size(); i++) assert(__builtin_popcountll(g[i] ^ g[i - 1]) == 1);
    // BIT-07 / BIT-08
    for (int k = 0; k <= 4; k++) {
      std::vector<std::vector<int>> c, mc;
      A::for_each_combination(n, k, [&](const std::vector<int>& v) { c.push_back(v); });
      A::for_each_multicombination(n, k, [&](const std::vector<int>& v) { mc.push_back(v); });
      std::vector<std::vector<int>> ec, emc;
      std::vector<int> v(static_cast<size_t>(k));
      auto rec = [&](auto&& self, int i, int lo) -> void {
        if (i == k) {
          bool strict = true;
          for (int j = 1; j < k; j++) strict &= v[size_t(j - 1)] < v[size_t(j)];
          emc.push_back(v);
          if (strict) ec.push_back(v);
          return;
        }
        for (int x = lo; x < n; x++) v[size_t(i)] = x, self(self, i + 1, x);
      };
      rec(rec, 0, 0);
      assert(c == ec && mc == emc && std::is_sorted(c.begin(), c.end()));
    }
    // BIT-09：分割数 p(n)
    {
      const int pn[] = {1, 1, 2, 3, 5, 7, 11, 15, 22};
      std::vector<std::vector<int>> ps;
      A::for_each_partition(n, [&](const std::vector<int>& v) {
        assert(std::accumulate(v.begin(), v.end(), 0) == n && std::is_sorted(v.rbegin(), v.rend()));
        ps.push_back(v);
      });
      assert(int(ps.size()) == pn[n] && std::is_sorted(ps.rbegin(), ps.rend()));
    }
    // BIT-10：Bell 数
    {
      const int bell[] = {1, 1, 2, 5, 15, 52, 203, 877, 4140};
      std::set<std::vector<int>> seen;
      A::for_each_set_partition(n, [&](const std::vector<int>& l) {
        int mx = -1;
        for (int x : l) assert(x <= mx + 1), mx = std::max(mx, x);
        seen.insert(l);
      });
      assert(int(seen.size()) == bell[n]);
    }
    // BIT-11：(n-1)!!
    if (n % 2 == 0) {
      int expect = 1;
      for (int i = n - 1; i > 0; i -= 2) expect *= i;
      int cnt = 0;
      A::for_each_perfect_matching(n, [&](const std::vector<std::pair<int, int>>& pr) {
        std::vector<int> used(size_t(n), 0);
        for (size_t i = 0; i < pr.size(); i++) {
          assert(pr[i].first < pr[i].second);
          if (i) assert(pr[i - 1].first < pr[i].first);
          used[size_t(pr[i].first)]++, used[size_t(pr[i].second)]++;
        }
        for (int u : used) assert(u == 1);
        cnt++;
      });
      assert(cnt == expect);
    }
    // BIT-12
    {
      std::vector<int> p(static_cast<size_t>(n));
      std::iota(p.begin(), p.end(), 0);
      u64 r = 0;
      do {
        assert(A::permutation_rank(p) == r);
        assert(A::permutation_unrank(n, r) == p);
        r++;
      } while (std::next_permutation(p.begin(), p.end()));
    }
  }
  {  // BIT-06
    std::vector<std::vector<int>> got;
    A::for_each_product({2, 1, 3}, [&](const std::vector<int>& v) { got.push_back(v); });
    assert(got.size() == 6 && (got[1] == std::vector<int>{0, 0, 1}) && (got.back() == std::vector<int>{1, 0, 2}));
    int cnt = 0;
    A::for_each_product({}, [&](const std::vector<int>& v) { cnt += v.empty(); });
    A::for_each_product({3, 0}, [&](const std::vector<int>&) { cnt += 100; });
    assert(cnt == 1);
    std::vector<int> big(20);
    std::iota(big.begin(), big.end(), 0);
    std::reverse(big.begin(), big.end());
    assert(A::permutation_rank(big) == 2432902008176640000ULL - 1);
    assert(A::permutation_unrank(20, 2432902008176640000ULL - 1) == big);
  }
  std::puts("enumerate: ok");
}
