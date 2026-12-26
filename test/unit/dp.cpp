#undef NDEBUG
#include "../../cpp/include/dp/dp.hpp"

#include <algorithm>
#include <cassert>
#include <cstdio>
#include <functional>
#include <numeric>
#include <random>
#include <string>
#include <vector>

namespace A = amentorimaru;
using ll = long long;
static std::mt19937 mt(23);
static int rnd(int lo, int hi) { return lo + int(mt() % unsigned(hi - lo + 1)); }
static size_t z(int x) { return static_cast<size_t>(x); }

int main() {
  {  // guide の例
    std::vector<int> a = {3, 1, 2, 2, 4};
    assert(A::lis(a).size() == 3 && A::lis(a, false).size() == 4);
    assert(A::lcs(std::string("abcbdab"), std::string("bdcaba")).size() == 4);
    assert(A::edit_distance(std::string("kitten"), std::string("sitting")) == 3);
  }
  for (int it = 0; it < 500; it++) {
    int n = rnd(0, 10), m = rnd(0, 10);
    std::vector<int> a(z(n)), b(z(m));
    for (auto& x : a) x = rnd(0, 3);
    for (auto& x : b) x = rnd(0, 3);
    // DP-01：全部分集合と比較
    for (bool strict : {true, false}) {
      auto idx = A::lis(a, strict);
      for (size_t i = 1; i < idx.size(); i++) {
        assert(idx[i - 1] < idx[i]);
        if (strict) assert(a[z(idx[i - 1])] < a[z(idx[i])]);
        else assert(a[z(idx[i - 1])] <= a[z(idx[i])]);
      }
      size_t best = 0;
      for (int mask = 0; mask < (1 << n); mask++) {
        std::vector<int> s;
        for (int i = 0; i < n; i++)
          if (mask >> i & 1) s.push_back(a[z(i)]);
        bool ok = true;
        for (size_t i = 1; i < s.size(); i++) ok &= strict ? s[i - 1] < s[i] : s[i - 1] <= s[i];
        if (ok) best = std::max(best, s.size());
      }
      assert(idx.size() == best);
    }
    // DP-02：結果が両方の部分列で、長さが最大
    auto c = A::lcs(a, b);
    auto is_sub = [](const std::vector<int>& s, const std::vector<int>& t) {
      size_t j = 0;
      for (int x : t)
        if (j < s.size() && s[j] == x) j++;
      return j == s.size();
    };
    assert(is_sub(c, a) && is_sub(c, b));
    size_t best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
      std::vector<int> s;
      for (int i = 0; i < n; i++)
        if (mask >> i & 1) s.push_back(a[z(i)]);
      if (is_sub(s, b)) best = std::max(best, s.size());
    }
    assert(c.size() == best);
    // DP-03：再帰の愚直解
    std::vector<std::vector<int>> memo(z(n + 1), std::vector<int>(z(m + 1), -1));
    std::function<int(int, int)> ed = [&](int i, int j) -> int {
      if (i == 0) return j;
      if (j == 0) return i;
      int& r = memo[z(i)][z(j)];
      if (r >= 0) return r;
      return r = std::min({ed(i - 1, j) + 1, ed(i, j - 1) + 1, ed(i - 1, j - 1) + (a[z(i - 1)] != b[z(j - 1)])});
    };
    assert(A::edit_distance(a, b) == ed(n, m));
  }
  for (int it = 0; it < 300; it++) {
    int n = rnd(0, 10);
    std::vector<int> w(z(n)), v(z(n));
    for (auto& x : w) x = rnd(0, 70);
    for (auto& x : v) x = rnd(0, 20);
    int S = rnd(0, 300), W = rnd(0, 120);
    // DP-04（64 ビット境界をまたぐ和を含む）
    auto ss = A::subset_sums(w, S);
    std::vector<char> e(z(S + 1), 0);
    ll bestv = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
      int s = 0, val = 0;
      for (int i = 0; i < n; i++)
        if (mask >> i & 1) s += w[z(i)], val += v[z(i)];
      if (s <= S) e[z(s)] = 1;
      if (s <= W) bestv = std::max<ll>(bestv, val);
    }
    assert(ss == e);
    // DP-05 / DP-06
    std::vector<ll> wl(w.begin(), w.end()), vl(v.begin(), v.end());
    assert(A::knapsack_by_weight(wl, vl, ll(W)) == bestv);
    assert(A::knapsack_by_value(wl, vl, ll(W)) == bestv);
  }
  // DP-08：全順列と比較
  for (int it = 0; it < 200; it++) {
    int n = rnd(1, 7);
    const ll INF = A::infinity<ll>();
    std::vector<std::vector<ll>> d(z(n), std::vector<ll>(z(n)));
    for (auto& row : d)
      for (auto& x : row) x = mt() % 5 == 0 ? INF : rnd(0, 20);
    std::vector<int> p(z(n));
    std::iota(p.begin(), p.end(), 0);
    ll best = n == 1 ? 0 : INF;
    if (n > 1) do {
        ll c = 0;
        bool ok = true;
        for (int i = 0; i < n; i++) {
          ll x = d[z(p[z(i)])][z(p[z((i + 1) % n)])];
          if (x == INF) ok = false;
          else c += x;
        }
        if (ok) best = std::min(best, c);
      } while (std::next_permutation(p.begin() + 1, p.end()));
    assert(A::tsp(d) == best);
  }
  // DP-09：0..N で桁和が K の倍数の個数、3 の倍数かつ 4 を含まない個数
  for (int it = 0; it < 300; it++) {
    int N = rnd(0, 5000), K = rnd(1, 7);
    std::string up = std::to_string(N);
    ll c1 = A::digit_dp<ll>(up, K, 0, [&](int s, int d) { return (s + d) % K; }, [](int s) { return s == 0; });
    ll c2 = A::digit_dp<ll>(up, 3, 0, [](int s, int d) { return d == 4 ? -1 : (s * 10 + d) % 3; }, [](int s) { return s == 0; });
    ll e1 = 0, e2 = 0;
    for (int x = 0; x <= N; x++) {
      int ds = 0;
      bool four = false;
      for (int y = x; y; y /= 10) ds += y % 10, four |= y % 10 == 4;
      e1 += ds % K == 0;
      e2 += x % 3 == 0 && !four;
    }
    assert(c1 == e1 && c2 == e2);
  }
  {  // 2 進数：上限 "1011" (=11) 以下でビットが 2 個の数 {3,5,6,9,10} = 5
    ll c = A::digit_dp<ll>("1011", 4, 0, [](int s, int d) { return s + d > 3 ? -1 : s + d; }, [](int s) { return s == 2; }, 2);
    assert(c == 5);
  }
  // DP-13
  for (int it = 0; it < 300; it++) {
    int H = rnd(0, 6), W = rnd(0, 6);
    std::vector<std::string> g(z(H), std::string(z(W), '.'));
    for (auto& row : g)
      for (auto& ch : row)
        if (mt() % 3 == 0) ch = '#';
    auto ok = [&](int r, int c) { return g[z(r)][z(c)] == '.'; };
    ll best = 0;
    for (int r0 = 0; r0 < H; r0++)
      for (int r1 = r0; r1 < H; r1++)
        for (int c0 = 0; c0 < W; c0++)
          for (int c1 = c0; c1 < W; c1++) {
            bool all = true;
            for (int r = r0; r <= r1; r++)
              for (int c = c0; c <= c1; c++) all &= ok(r, c);
            if (all) best = std::max<ll>(best, ll(r1 - r0 + 1) * (c1 - c0 + 1));
          }
    assert(A::largest_rectangle(H, W, ok) == best);
  }
  assert(A::largest_rectangle(std::vector<int>{2, 1, 4, 5, 1, 3, 3}) == 8);
  std::puts("dp: ok");
}
