#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <random>
#include <set>
#include <vector>

#include "../../cpp/include/dp/dp_extra.hpp"
#include "../../cpp/include/dp/optimization.hpp"
#include "../../cpp/include/math/game.hpp"
#include "../../cpp/include/math/modint.hpp"

namespace A = amentorimaru;
static std::mt19937_64 mt(11);
static int ri(int l, int r) { return static_cast<int>(mt() % static_cast<unsigned long long>(r - l + 1)) + l; }
static std::size_t z(long long x) { return static_cast<std::size_t>(x); }
using ll64 = long long;
const ll64 INF = std::numeric_limits<ll64>::max();

// 小さな行列で使う Monge な重み（凸関数の差）
static std::vector<std::vector<ll64>> monge(int n, int m) {
  std::vector<std::vector<ll64>> a(z(n), std::vector<ll64>(z(m)));
  std::vector<ll64> px(z(n)), py(z(m));
  for (auto& x : px) x = ri(0, 30);
  for (auto& y : py) y = ri(0, 30);
  std::sort(px.begin(), px.end());
  std::sort(py.begin(), py.end());
  for (int i = 0; i < n; i++)
    for (int j = 0; j < m; j++) {
      ll64 d = px[z(i)] - py[z(j)];
      a[z(i)][z(j)] = d * d + ri(0, 0);
    }
  return a;
}

int main() {
  for (int trial = 0; trial < 200; trial++) {  // DP-07
    int n = ri(0, 4), W = ri(0, 20);
    std::vector<int> w(z(n));
    std::vector<ll64> v(z(n)), c(z(n));
    for (int i = 0; i < n; i++) w[z(i)] = ri(1, 6), v[z(i)] = ri(-3, 10), c[z(i)] = ri(0, 4);
    ll64 best = 0;
    std::vector<int> k(z(n), 0);
    std::function<void(int, int, ll64)> rec = [&](int i, int ws, ll64 vs) {
      if (ws > W) return;
      if (i == n) { best = std::max(best, vs); return; }
      for (int t = 0; t <= c[z(i)]; t++) rec(i + 1, ws + t * w[z(i)], vs + t * v[z(i)]);
    };
    rec(0, 0, 0);
    assert(A::bounded_knapsack(w, v, c, W) == best);
  }
  for (int trial = 0; trial < 50; trial++) {  // DP-10 / OPT-07 石の併合、DP-14
    int n = ri(1, 9);
    std::vector<ll64> a(z(n)), ps(z(n) + 1, 0);
    for (auto& x : a) x = ri(1, 20);
    for (int i = 0; i < n; i++) ps[z(i + 1)] = ps[z(i)] + a[z(i)];
    auto dp = A::interval_dp<ll64>(n, [&](int l, int, int r) { return ps[z(r)] - ps[z(l)]; });
    std::function<ll64(int, int)> br = [&](int l, int r) -> ll64 {
      if (r - l == 1) return 0;
      ll64 b = INF;
      for (int m = l + 1; m < r; m++) b = std::min(b, br(l, m) + br(m, r) + ps[z(r)] - ps[z(l)]);
      return b;
    };
    assert(dp[0][z(n)] == br(0, n));
    assert(A::knuth_dp<ll64>(n, [&](int l, int r) { return ps[z(r)] - ps[z(l)]; }) == br(0, n));
    std::function<ll64(int, int)> bst = [&](int l, int r) -> ll64 {
      if (l >= r) return 0;
      ll64 b = INF;
      for (int m = l; m < r; m++) b = std::min(b, bst(l, m) + bst(m + 1, r));
      return b + ps[z(r)] - ps[z(l)];
    };
    assert(A::optimal_bst(a) == bst(0, n));
  }
  for (int trial = 0; trial < 60; trial++) {  // DP-11
    int H = ri(1, 4), W = ri(1, 4);
    std::vector<std::vector<int>> ok(z(H), std::vector<int>(z(W)));
    for (auto& r : ok) for (auto& x : r) x = ri(0, 3) > 0;
    ll64 cnt = 0;
    for (int mask = 1; mask < (1 << (H * W)); mask++) {
      bool good = true;
      int first = -1, total = 0;
      for (int i = 0; i < H * W; i++)
        if (mask >> i & 1) {
          total++;
          if (!ok[z(i / W)][z(i % W)]) good = false;
          if (first < 0) first = i;
        }
      if (!good) continue;
      std::vector<int> st{first}, seen(z(H * W), 0);
      seen[z(first)] = 1;
      int got = 0;
      while (!st.empty()) {
        int v = st.back();
        st.pop_back();
        got++;
        int r = v / W, c = v % W;
        int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        for (int d = 0; d < 4; d++) {
          int nr = r + dr[d], nc = c + dc[d];
          if (nr < 0 || nr >= H || nc < 0 || nc >= W) continue;
          int u = nr * W + nc;
          if ((mask >> u & 1) && !seen[z(u)]) seen[z(u)] = 1, st.push_back(u);
        }
      }
      if (got == total) cnt++;
    }
    assert(A::count_connected_subsets<ll64>(H, W, [&](int r, int c) { return ok[z(r)][z(c)] != 0; }) == cnt);
  }
  for (int trial = 0; trial < 200; trial++) {  // DP-12
    int n = ri(1, 10);
    std::vector<int> a(z(n));
    for (auto& x : a) x = ri(-5, 5);
    auto [s, l, r] = A::max_subarray(a);
    int best = a[0];
    for (int i = 0; i < n; i++) for (int j = i + 1; j <= n; j++) {
      int t = 0;
      for (int k = i; k < j; k++) t += a[z(k)];
      best = std::max(best, t);
    }
    int t = 0;
    for (int k = l; k < r; k++) t += a[z(k)];
    assert(s == best && t == best && l < r);
  }
  for (int trial = 0; trial < 100; trial++) {  // OPT-01..04
    std::vector<std::pair<ll64, ll64>> lines;
    int n = ri(1, 20);
    for (int i = 0; i < n; i++) lines.push_back({ri(-10, 10), ri(-50, 50)});
    auto brute = [&](ll64 x, std::size_t upto) {
      ll64 b = INF;
      for (std::size_t i = 0; i < upto; i++) b = std::min(b, lines[i].first * x + lines[i].second);
      return b;
    };
    A::DynamicCHT<ll64> dc;
    A::LiChaoTree<ll64> lc(-20, 21), seg(-20, 21);
    std::vector<std::array<ll64, 4>> segs;
    for (std::size_t i = 0; i < lines.size(); i++) {
      dc.add(lines[i].first, lines[i].second);
      lc.add_line(lines[i].first, lines[i].second);
      ll64 l = ri(-25, 25), r = ri(-25, 25);
      if (l > r) std::swap(l, r);
      seg.add_segment(l, r, lines[i].first, lines[i].second);
      segs.push_back({l, r, lines[i].first, lines[i].second});
      ll64 x = ri(-20, 20);
      assert(dc.query(x) == brute(x, i + 1) && lc.query(x) == brute(x, i + 1));
      ll64 sb = INF;
      for (auto& s : segs) if (s[0] <= x && x < s[1]) sb = std::min(sb, s[2] * x + s[3]);
      assert(seg.query(x) == sb);
    }
    auto sorted = lines;
    std::sort(sorted.begin(), sorted.end(), [](auto& a, auto& b) { return a.first > b.first; });
    A::MonotoneCHT<ll64> mc, mc2;
    for (auto& [a, b] : sorted) mc.add(a, b), mc2.add(a, b);
    for (int x = -20; x <= 20; x++) assert(mc.query(x) == brute(x, lines.size()) && mc2.query_monotone(x) == brute(x, lines.size()));
  }
  for (int trial = 0; trial < 300; trial++) {  // OPT-05 を点ごとの関数値で照合
    A::SlopeTrick<ll64> st;
    std::vector<ll64> f(81, 0);  // x = -40..40
    for (int q = 0; q < 8; q++) {
      int op = ri(0, 6);
      ll64 a = ri(-10, 10);
      std::vector<ll64> g = f;
      if (op == 0) { st.add_x_minus_a(a); for (int i = 0; i < 81; i++) g[z(i)] += std::max(0LL, i - 40 - a); }
      else if (op == 1) { st.add_a_minus_x(a); for (int i = 0; i < 81; i++) g[z(i)] += std::max(0LL, a - (i - 40)); }
      else if (op == 2) { st.add_abs(a); for (int i = 0; i < 81; i++) g[z(i)] += std::abs(i - 40 - a); }
      else if (op == 3) { st.add_const(a); for (auto& x : g) x += a; }
      else if (op == 4) { st.prefix_min(); for (int i = 1; i < 81; i++) g[z(i)] = std::min(g[z(i)], g[z(i - 1)]); }
      else if (op == 5) { st.suffix_min(); for (int i = 79; i >= 0; i--) g[z(i)] = std::min(g[z(i)], g[z(i + 1)]); }
      else {
        ll64 lo = ri(-2, 2), hi = lo + ri(0, 3);
        st.sliding_min(lo, hi);
        for (int i = 0; i < 81; i++) {
          ll64 b = 1LL << 40;
          for (ll64 y = i - hi; y <= i - lo; y++) if (0 <= y && y < 81) b = std::min(b, f[z(y)]);
          g[z(i)] = b;  // 端は範囲外の値を使えないので中央だけ照合する
        }
      }
      f = g;
    }
    for (int x = -15; x <= 15; x++) assert(st.get(x) == f[z(x + 40)]);
    ll64 mn = *std::min_element(f.begin() + 25, f.begin() + 56);
    auto [L, R] = st.argmin();
    if (L >= -15 && R <= 15) assert(st.min() == mn);
    if (L >= -15 && L <= 15) assert(st.get(L) == st.min());
  }
  for (int trial = 0; trial < 100; trial++) {  // OPT-06 / 08 / 09 / 12
    int n = ri(1, 15), m = ri(1, 15);
    auto a = monge(n, m);
    auto f = [&](int i, int j) { return a[z(i)][z(j)]; };
    auto mm = A::monotone_minima(n, m, f), sm = A::smawk(n, m, f);
    for (int i = 0; i < n; i++) {
      int b = 0;
      for (int j = 1; j < m; j++) if (a[z(i)][z(j)] < a[z(i)][z(b)]) b = j;
      assert(a[z(i)][z(mm[z(i)])] == a[z(i)][z(b)] && a[z(i)][z(sm[z(i)])] == a[z(i)][z(b)]);
    }
    // 区間分割: 費用 (Σ)^2（Monge）
    std::vector<ll64> v(z(n)), ps(z(n) + 1, 0);
    for (auto& x : v) x = ri(0, 9);
    for (int i = 0; i < n; i++) ps[z(i + 1)] = ps[z(i)] + v[z(i)];
    auto cost = [&](int j, int i) { ll64 s = ps[z(i)] - ps[z(j)]; return s * s + 5; };
    std::vector<ll64> prev(z(n) + 1, INF);
    prev[0] = 0;
    for (int k = 0; k < 3; k++) {
      auto nx = A::divide_and_conquer_dp(prev, cost);
      for (int i = 1; i <= n; i++) {
        ll64 b = INF;
        for (int j = 0; j < i; j++) if (prev[z(j)] != INF) b = std::min(b, prev[z(j)] + cost(j, i));
        assert(nx[z(i)] == b);
      }
      prev = nx;
    }
    auto lr = A::larsch<ll64>(n + 1, cost);
    std::vector<ll64> d(z(n) + 1, INF);
    d[0] = 0;
    for (int i = 1; i <= n; i++) for (int j = 0; j < i; j++) d[z(i)] = std::min(d[z(i)], d[z(j)] + cost(j, i));
    assert(lr == d);
    // OPT-10: ちょうど k 区間に分ける最小費用
    for (int k = 1; k <= n; k++) {
      std::vector<ll64> p(z(n) + 1, INF);
      p[0] = 0;
      for (int t = 0; t < k; t++) p = A::divide_and_conquer_dp(p, cost);
      auto solve = [&](ll64 lam) {
        std::vector<ll64> dd(z(n) + 1, INF);
        std::vector<int> cnt(z(n) + 1, 0);
        dd[0] = 0;
        for (int i = 1; i <= n; i++)
          for (int j = 0; j < i; j++) {
            ll64 val = dd[z(j)] + cost(j, i) + lam;
            if (val < dd[z(i)] || (val == dd[z(i)] && cnt[z(j)] + 1 < cnt[z(i)])) dd[z(i)] = val, cnt[z(i)] = cnt[z(j)] + 1;
          }
        return std::pair<ll64, int>{dd[z(n)], cnt[z(n)]};
      };
      assert(A::aliens<ll64>(k, solve, -100000LL, 100000LL) == p[z(n)]);
    }
  }
  for (int trial = 0; trial < 200; trial++) {  // OPT-11
    auto conv = [&](int n) {
      std::vector<ll64> d(z(n));
      for (auto& x : d) x = ri(-10, 10);
      std::sort(d.begin(), d.end());
      std::vector<ll64> a(z(n) + 1);
      a[0] = ri(-10, 10);
      for (int i = 0; i < n; i++) a[z(i + 1)] = a[z(i)] + d[z(i)];
      return a;
    };
    auto a = conv(ri(0, 6)), b = conv(ri(0, 6));
    auto c = A::min_plus_convex(a, b);
    for (std::size_t k = 0; k < c.size(); k++) {
      ll64 best = INF;
      for (std::size_t i = 0; i < a.size(); i++) if (k >= i && k - i < b.size()) best = std::min(best, a[i] + b[k - i]);
      assert(c[k] == best);
    }
  }
  for (int trial = 0; trial < 100; trial++) {  // GAME-01..05
    int n = ri(1, 12);
    std::vector<std::vector<int>> dag(z(n)), g(z(n));
    for (int v = 0; v < n; v++) for (int u = 0; u < n; u++) {
      if (u > v && ri(0, 3) == 0) dag[z(v)].push_back(u);
      if (ri(0, 4) == 0) g[z(v)].push_back(u);
    }
    auto gr = A::grundy(dag);
    for (int v = n - 1; v >= 0; v--) {
      std::set<int> s;
      for (int u : dag[z(v)]) s.insert(gr[z(u)]);
      int m = 0;
      while (s.count(m)) m++;
      assert(gr[z(v)] == m);
    }
    // 勝敗: 深さ制限つき反復で確かめる
    auto res = A::solve_game(g);
    std::vector<int> val(z(n), 0);  // 長さ制限 L の値（引き分けは 0）
    for (int it = 0; it < 4 * n + 4; it++) {
      std::vector<int> nv(z(n));
      for (int v = 0; v < n; v++) {
        if (g[z(v)].empty()) { nv[z(v)] = -1; continue; }
        bool win = false, all_lose = true;
        for (int u : g[z(v)]) {
          if (val[z(u)] == -1) win = true;
          if (val[z(u)] != 1) all_lose = false;
        }
        nv[z(v)] = win ? 1 : all_lose ? -1 : 0;
      }
      val = nv;
    }
    assert(res == val);
    std::vector<int> piles(z(ri(1, 4)));
    for (auto& p : piles) p = ri(0, 3);
    std::map<std::vector<int>, std::pair<bool, bool>> memo;  // 通常, misère
    std::function<std::pair<bool, bool>(std::vector<int>)> solve = [&](std::vector<int> s) -> std::pair<bool, bool> {
      std::sort(s.begin(), s.end());
      if (memo.count(s)) return memo[s];
      bool any = false, nw = false, mw = false;
      for (std::size_t i = 0; i < s.size(); i++)
        for (int t = 1; t <= s[i]; t++) {
          any = true;
          auto u = s;
          u[i] -= t;
          auto r = solve(u);
          if (!r.first) nw = true;
          if (!r.second) mw = true;
        }
      if (!any) mw = true;  // 動けない＝相手が最後を取った
      return memo[s] = {nw, mw};
    };
    auto r = solve(piles);
    assert(A::nim_first_wins(piles) == r.first);
    assert(A::misere_nim_first_wins(piles) == r.second);
    assert(A::grundy_sum(piles) == (piles[0] ^ (piles.size() > 1 ? A::grundy_sum(std::vector<int>(piles.begin() + 1, piles.end())) : 0)));
  }
  {  // GAME-06..09
    std::vector<std::uint64_t> fib{0, 1};
    for (int i = 2; i < 92; i++) fib.push_back(fib[z(i - 1)] + fib[z(i - 2)]);
    for (int k = 0; k + 1 < 92; k++)
      for (std::uint64_t m : {1ULL, 2ULL, 1000000007ULL, (1ULL << 62) + 7}) {
        auto [a, b] = A::fibonacci(static_cast<std::uint64_t>(k), m);
        assert(a == fib[z(k)] % m && b == fib[z(k + 1)] % m);
      }
    for (int t = 0; t < 300; t++) {
      std::uint64_t a = mt() % 100, r = mt() % 100, k = mt() % 30, m = mt() % 1000 + 1;
      std::uint64_t s = 0, p = a % m;
      for (std::uint64_t i = 0; i < k; i++) s = (s + p) % m, p = p * r % m;
      assert(A::geometric_sum(a, r, k, m) == s);
      // 任意の環: 整数（オーバーフローしない範囲）
      long long ra = ri(-3, 3), rr = ri(-3, 3);
      int kk = ri(0, 10);
      long long s2 = 0, p2 = ra;
      for (int i = 0; i < kk; i++) s2 += p2, p2 *= rr;
      assert(A::geometric_sum<long long>(ra, rr, static_cast<std::uint64_t>(kk)) == s2);
    }
    // GAME-07：整数 4 引数は必ず第 4 引数を法とする（NEXT.md 第2回 2）
    assert(A::geometric_sum(1, 2, 3, 5) == 2);
    assert(A::geometric_sum(1, 2, 3, 1) == 0);
    assert(A::geometric_sum(1U, 2U, 3, 5U) == 2);
    assert(A::geometric_sum(1LL, 2, 3U, 5ULL) == 2);
    assert(A::geometric_sum(std::uint64_t{1}, std::uint64_t{2}, std::uint64_t{3}, std::uint64_t{5}) == 2);
    assert(A::geometric_sum(-1, 2, 3, 5) == 3);                        // -7 ≡ 3
    assert(A::geometric_sum(1, -1, 3, 5) == 1);                        // 1 - 1 + 1
    assert(A::geometric_sum(3, 0, 0, 7) == 0 && A::geometric_sum(3, 0, 1, 7) == 3 && A::geometric_sum(3, 0, 5, 7) == 3);
    assert(A::geometric_sum(3, 1, 5, 7) == 15 % 7);
    assert(A::geometric_sum(1, 2, 64, (1ULL << 63) + 1) == ((~0ULL) % ((1ULL << 63) + 1)));
    {
      using mint = A::modint998244353;
      for (int r = 0; r < 5; r++)
        for (std::uint64_t k = 0; k < 8; k++) {
          mint want = 0, p = 3;
          for (std::uint64_t i = 0; i < k; i++) want += p, p *= mint(r);
          assert(A::geometric_sum(mint(3), mint(r), k) == want);
          assert(A::geometric_sum_with_one(mint(3), mint(r), k, mint(1)) == want);
        }
      // 3 引数の整数（環として）は使わない冪を作らない（review-round2 GAME-07）
      assert(A::geometric_sum(1, 50000, 2) == 50001);
      assert(A::geometric_sum(1LL, 4000000000LL, 2) == 4000000001LL);
      assert(A::geometric_sum(1LL, 4000000000LL, 0) == 0 && A::geometric_sum(7LL, 4000000000LL, 1) == 7);
      assert(A::geometric_sum_with_one(1LL, 4000000000LL, 2, 1LL) == 4000000001LL);
      for (long long r : {0LL, 1LL, 2LL, 3LL, -2LL, 1000LL})
        for (std::uint64_t k = 0; k <= 6; k++) {
          long long want = 0, t = 5;
          for (std::uint64_t i = 0; i < k; i++) want += t, t *= r;
          assert(A::geometric_sum(5LL, r, k) == want && A::geometric_sum_with_one(5LL, r, k, 1LL) == want);
        }
      // 3 引数の整数（環として）は最後の r^k を作らない：2^62 + … は long long に収まる
      assert(A::geometric_sum<long long>(1, 2, 62) == (1LL << 62) - 1);
    }
    for (int t = 0; t < 100; t++) {
      std::vector<A::LinearFractional<long long>> fs;
      for (int i = 0; i < 3; i++) fs.push_back({ri(-3, 3), ri(-3, 3), ri(-3, 3), ri(-3, 3)});
      auto h = A::compose_all(fs);
      // x = p/q を射影的に適用して比べる
      long long p = ri(-5, 5), q = ri(1, 5), pp = p, qq = q;
      for (auto& f : fs) {
        long long np = f.a * pp + f.b * qq, nq = f.c * pp + f.d * qq;
        pp = np, qq = nq;
      }
      assert(h.a * p + h.b * q == pp && h.c * p + h.d * q == qq);
    }
    for (int t = 0; t < 300; t++) {
      long long p = ri(0, 1000), q = ri(1, 1000);
      auto cf = A::continued_fraction(p, q);
      auto cv = A::convergents(cf);
      long long g = std::gcd(p, q);
      assert(cv.back().first == p / g && cv.back().second == q / g);
      for (std::size_t i = 1; i < cf.size(); i++) assert(cf[i] >= 1);
    }
  }
  return 0;
}
