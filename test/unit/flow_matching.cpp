#undef NDEBUG
#include <algorithm>
#include <array>
#include <cassert>
#include <functional>
#include <numeric>
#include <random>
#include <set>
#include <tuple>
#include <vector>

#include "../../cpp/include/base/base.hpp"
#include "../../cpp/include/graph/flow.hpp"
#include "../../cpp/include/graph/matching.hpp"

namespace A = amentorimaru;

static std::mt19937_64 mt(17);
static int ri(int l, int r) { return static_cast<int>(mt() % static_cast<unsigned long long>(r - l + 1)) + l; }
static std::size_t z(int x) { return static_cast<std::size_t>(x); }

// 全カットの最小（s を含み t を含まない集合）
static long long brute_min_cut(int n, const std::vector<std::tuple<int, int, long long>>& es, int s, int t) {
  long long best = -1;
  for (int mask = 0; mask < (1 << n); mask++) {
    if (!(mask >> s & 1) || (mask >> t & 1)) continue;
    long long c = 0;
    for (auto& [u, v, w] : es) if ((mask >> u & 1) && !(mask >> v & 1)) c += w;
    if (best < 0 || c < best) best = c;
  }
  return best;
}

int main() {
  for (int trial = 0; trial < 300; trial++) {
    const int n = ri(2, 6), m = ri(0, 10);
    std::vector<std::tuple<int, int, long long>> es;
    for (int i = 0; i < m; i++) es.push_back({ri(0, n - 1), ri(0, n - 1), ri(0, 9)});
    const int s = 0, t = n - 1;
    {  // FLOW-01
      A::MaxFlow<long long> f(n);
      for (auto& [u, v, c] : es) f.add_edge(u, v, c);
      const long long want = brute_min_cut(n, es, s, t);
      assert(f.flow(s, t) == want);
      // 流量保存と容量
      std::vector<long long> bal(z(n), 0);
      for (auto& e : f.edges()) {
        assert(0 <= e.flow && e.flow <= e.cap);
        bal[z(e.from)] -= e.flow, bal[z(e.to)] += e.flow;
      }
      for (int v = 1; v + 1 < n; v++) assert(bal[z(v)] == 0);
      assert(bal[z(t)] == want);
      auto cut = f.min_cut(s);
      long long c = 0;
      for (auto& [u, v, w] : es) if (cut[z(u)] && !cut[z(v)]) c += w;
      assert(cut[z(s)] && !cut[z(t)] && c == want);
      // limit 付き
      A::MaxFlow<long long> g2(n);
      for (auto& [u, v, c2] : es) g2.add_edge(u, v, c2);
      const long long lim = ri(0, 10);
      assert(g2.flow(s, t, lim) == std::min(lim, want));
    }
    {  // FLOW-02 / FLOW-04: 単位容量に分解して小さな流量ごとに総当たり
      std::vector<std::tuple<int, int, int, long long>> ce;  // u v cap cost
      for (int i = 0; i < m; i++) ce.push_back({ri(0, n - 1), ri(0, n - 1), ri(0, 2), ri(-3, 5)});
      // 負閉路が無いものだけ使う（正容量の辺で Bellman-Ford）
      std::vector<long long> d(z(n), 0);
      bool negcyc = false;
      for (int it = 0; it <= n; it++) {
        bool upd = false;
        for (auto& [u, v, c, w] : ce) if (c > 0 && d[z(u)] + w < d[z(v)]) d[z(v)] = d[z(u)] + w, upd = true;
        if (!upd) break;
        if (it == n) negcyc = true;
      }
      if (!negcyc) {
        A::MinCostFlow<int, long long> f(n);
        for (auto& [u, v, c, w] : ce) f.add_edge(u, v, c, w);
        auto sl = f.slope(s, t);
        // 流量 k の最小費用を総当たり（各辺の流量 0..cap）
        std::vector<long long> best(20, A::infinity<long long>());
        std::vector<int> fl(ce.size(), 0);
        std::function<void(std::size_t)> rec = [&](std::size_t i) {
          if (i == ce.size()) {
            std::vector<int> bal(z(n), 0);
            long long cost = 0;
            for (std::size_t k = 0; k < ce.size(); k++) {
              auto& [u, v, c, w] = ce[k];
              bal[z(u)] -= fl[k], bal[z(v)] += fl[k], cost += fl[k] * w;
            }
            for (int v = 1; v + 1 < n; v++) if (bal[z(v)] != 0) return;
            if (bal[z(t)] < 0) return;
            // 閉路だけの流れも含めた最小（循環で負になる場合は負閉路なので除外済み）
            best[z(bal[z(t)])] = std::min(best[z(bal[z(t)])], cost);
            return;
          }
          for (int x = 0; x <= std::get<2>(ce[i]); x++) fl[i] = x, rec(i + 1);
        };
        rec(0);
        const int F = sl.back().first;
        for (int k = F + 1; k < 20; k++) assert(best[z(k)] == A::infinity<long long>());
        // 折れ線上の値と比べる
        for (int k = 0; k <= F; k++) {
          long long c = 0;
          for (std::size_t i = 0; i + 1 < sl.size(); i++) {
            auto [f0, c0] = sl[i];
            auto [f1, c1] = sl[i + 1];
            if (f0 <= k && k <= f1) c = c0 + (c1 - c0) / (f1 - f0) * (k - f0);
          }
          if (k == 0) c = 0;
          assert(c == best[z(k)]);
        }
        // 折れ点の単価は狭義単調増加
        for (std::size_t i = 2; i < sl.size(); i++) {
          auto s1 = (sl[i - 1].second - sl[i - 2].second) * (sl[i].first - sl[i - 1].first);
          auto s2 = (sl[i].second - sl[i - 1].second) * (sl[i - 1].first - sl[i - 2].first);
          assert(s1 < s2);
        }
        A::MinCostFlow<int, long long> f2(n);
        for (auto& [u, v, c, w] : ce) f2.add_edge(u, v, c, w);
        const int k = ri(0, 4);
        auto ex = f2.exact(s, t, k);
        assert(ex.has_value() == (k <= F));
        if (ex) assert(*ex == best[z(k)]);
      }
    }
    {  // FLOW-03
      std::vector<std::tuple<int, int, int, int>> be;
      for (int i = 0; i < std::min(m, 7); i++) {
        int lo = ri(0, 2), hi = lo + ri(0, 2);
        be.push_back({ri(0, n - 1), ri(0, n - 1), lo, hi});
      }
      // 総当たり: 循環の可否と s→t 最大流
      bool circ = false;
      const int NONE = -1000000;
      int best = NONE;
      std::vector<int> fl(be.size());
      std::function<void(std::size_t)> rec = [&](std::size_t i) {
        if (i == be.size()) {
          std::vector<int> bal(z(n), 0);
          for (std::size_t k = 0; k < be.size(); k++) bal[z(std::get<0>(be[k]))] -= fl[k], bal[z(std::get<1>(be[k]))] += fl[k];
          bool ok = true;
          for (int v = 0; v < n; v++) if (bal[z(v)] != 0) ok = false;
          if (ok) circ = true;
          ok = true;
          for (int v = 0; v < n; v++) if (v != s && v != t && bal[z(v)] != 0) ok = false;
          if (ok && bal[z(t)] == -bal[z(s)]) best = std::max(best, bal[z(t)]);
          return;
        }
        for (int x = std::get<2>(be[i]); x <= std::get<3>(be[i]); x++) fl[i] = x, rec(i + 1);
      };
      rec(0);
      A::BoundedFlow<long long> b1(n), b2(n);
      for (auto& [u, v, lo, hi] : be) b1.add_edge(u, v, lo, hi), b2.add_edge(u, v, lo, hi);
      assert(b1.circulation() == circ);
      auto mf = b2.max_flow(s, t);
      // 最大流が負になり得る（t→s 向きの流れが強制される）場合も best は bal[t] の最大
      assert(mf.has_value() == (best != NONE));
      if (mf) {
        assert(*mf == best);
        std::vector<long long> bal(z(n), 0);
        for (std::size_t k = 0; k < be.size(); k++) {
          auto x = b2.flow_of(static_cast<int>(k));
          assert(std::get<2>(be[k]) <= x && x <= std::get<3>(be[k]));
          bal[z(std::get<0>(be[k]))] -= x, bal[z(std::get<1>(be[k]))] += x;
        }
        assert(bal[z(t)] == *mf);
      }
    }
    {  // FLOW-05
      const int k = ri(1, 5);
      A::ProjectSelection ps(k);
      std::vector<std::array<long long, 2>> un(z(k));
      std::vector<std::tuple<int, int, std::array<long long, 4>>> pr;
      for (int i = 0; i < k; i++) {
        un[z(i)] = {ri(-5, 5), ri(-5, 5)};
        ps.add_unary(i, un[z(i)][0], un[z(i)][1]);
      }
      for (int q = 0; q < 5; q++) {
        int i = ri(0, k - 1), j = ri(0, k - 1);
        if (i == j) continue;
        std::array<long long, 4> c{ri(-5, 5), ri(-5, 5), ri(-5, 5), ri(-5, 5)};
        if (c[1] + c[2] < c[0] + c[3]) c[1] += c[0] + c[3] - c[1] - c[2];
        pr.push_back({i, j, c});
        ps.add_pair(i, j, c[0], c[1], c[2], c[3]);
      }
      std::vector<std::tuple<int, int, int, int, long long>> ifs;
      for (int q = 0; q < 3; q++) {
        int i = ri(0, k - 1), j = ri(0, k - 1), a = ri(0, 1);
        ifs.push_back({i, a, j, 1 - a, ri(0, 5)});
        ps.add_if(i, a, j, 1 - a, std::get<4>(ifs.back()));
      }
      auto eval = [&](const std::vector<int>& x) {
        long long c = 0;
        for (int i = 0; i < k; i++) c += un[z(i)][z(x[z(i)])];
        for (auto& [i, j, cc] : pr) c += cc[z(2 * x[z(i)] + x[z(j)])];
        for (auto& [i, a, j, b, w] : ifs) if (x[z(i)] == a && x[z(j)] == b) c += w;
        return c;
      };
      long long best = A::infinity<long long>();
      for (int mask = 0; mask < (1 << k); mask++) {
        std::vector<int> x(z(k));
        for (int i = 0; i < k; i++) x[z(i)] = mask >> i & 1;
        best = std::min(best, eval(x));
      }
      auto [c, x] = ps.solve();
      assert(c == best && eval(x) == best);
    }
    {  // FLOW-06 / FLOW-07
      std::vector<std::vector<long long>> w(z(n), std::vector<long long>(z(n), 0));
      std::vector<std::tuple<int, int, long long>> ue;
      for (auto& [u, v, c] : es) {
        if (u == v) continue;
        w[z(u)][z(v)] += c, w[z(v)][z(u)] += c;
        ue.push_back({u, v, c});
      }
      long long best = -1;
      for (int mask = 1; mask + 1 < (1 << n); mask++) {
        long long c = 0;
        for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if ((mask >> u & 1) != (mask >> v & 1)) c += w[z(u)][z(v)];
        if (best < 0 || c < best) best = c;
      }
      auto [c, side] = A::stoer_wagner(w);
      assert(c == best && !side.empty() && static_cast<int>(side.size()) < n);
      long long c2 = 0;
      std::vector<char> in(z(n), 0);
      for (int v : side) in[z(v)] = 1;
      for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if (in[z(u)] != in[z(v)]) c2 += w[z(u)][z(v)];
      assert(c2 == best);
      A::GomoryHuTree<long long> gh(n, ue);
      for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) {
        if (u == v) continue;
        std::vector<std::tuple<int, int, long long>> both;
        for (auto& [a, b, cc] : ue) both.push_back({a, b, cc}), both.push_back({b, a, cc});
        assert(gh.min_cut(u, v) == brute_min_cut(n, both, u, v));
      }
    }
  }
  for (int trial = 0; trial < 300; trial++) {
    const int L = ri(1, 6), R = ri(1, 6), m = ri(0, 12);
    std::vector<std::pair<int, int>> es;
    for (int i = 0; i < m; i++) es.push_back({ri(0, L - 1), ri(0, R - 1)});
    {  // FLOW-08 / FLOW-09
      A::BipartiteMatching bm(L, R);
      for (auto [l, r] : es) bm.add_edge(l, r);
      const int k = bm.solve();
      // 総当たりの最大マッチング（辺部分集合）
      int best = 0;
      for (int mask = 0; mask < (1 << m); mask++) {
        std::set<int> ul, ur;
        bool ok = true;
        for (int i = 0; i < m && ok; i++) if (mask >> i & 1) {
          if (!ul.insert(es[z(i)].first).second || !ur.insert(es[z(i)].second).second) ok = false;
        }
        if (ok) best = std::max(best, __builtin_popcount(static_cast<unsigned>(mask)));
      }
      assert(k == best && static_cast<int>(bm.pairs().size()) == k);
      for (auto [l, r] : bm.pairs()) assert(std::count(es.begin(), es.end(), std::make_pair(l, r)) && bm.match_r[z(r)] == l);
      auto [cl, cr] = bm.min_vertex_cover();
      assert(static_cast<int>(cl.size() + cr.size()) == k);
      for (auto [l, r] : es) assert(std::count(cl.begin(), cl.end(), l) || std::count(cr.begin(), cr.end(), r));
    }
    {  // FLOW-15
      auto col = A::bipartite_edge_coloring(L, R, es);
      std::vector<int> deg(z(L + R), 0);
      for (auto [l, r] : es) deg[z(l)]++, deg[z(L + r)]++;
      const int D = es.empty() ? 0 : *std::max_element(deg.begin(), deg.end());
      std::set<std::pair<int, int>> used;
      for (std::size_t i = 0; i < es.size(); i++) {
        assert(0 <= col[i] && col[i] < D);
        assert(used.insert({es[i].first, col[i]}).second);
        assert(used.insert({L + es[i].second, col[i]}).second);
      }
    }
  }
  for (int trial = 0; trial < 300; trial++) {
    const int n = ri(1, 8), m = ri(0, 14);
    std::vector<std::pair<int, int>> es;
    std::vector<long long> w;
    for (int i = 0; i < m; i++) es.push_back({ri(0, n - 1), ri(0, n - 1)}), w.push_back(ri(1, 20));
    // 総当たり（辺部分集合）
    int best = 0;
    long long bestw = 0;
    for (int mask = 0; mask < (1 << m); mask++) {
      std::set<int> used;
      bool ok = true;
      long long s = 0;
      for (int i = 0; i < m && ok; i++) if (mask >> i & 1) {
        auto [u, v] = es[z(i)];
        if (u == v || !used.insert(u).second || !used.insert(v).second) ok = false;
        s += w[z(i)];
      }
      if (!ok) continue;
      best = std::max(best, __builtin_popcount(static_cast<unsigned>(mask)));
      bestw = std::max(bestw, s);
    }
    {  // FLOW-10
      auto mate = A::general_matching(n, es);
      int cnt = 0;
      for (int v = 0; v < n; v++) {
        int u = mate[z(v)];
        if (u < 0) continue;
        assert(mate[z(u)] == v && u != v);
        assert(std::count(es.begin(), es.end(), std::make_pair(u, v)) || std::count(es.begin(), es.end(), std::make_pair(v, u)));
        cnt++;
      }
      assert(cnt / 2 == best);
    }
    {  // FLOW-11
      A::WeightedMatching wm(n);
      for (int i = 0; i < m; i++) wm.add_edge(es[z(i)].first, es[z(i)].second, w[z(i)]);
      auto [tot, mate] = wm.solve();
      assert(tot == bestw);
      long long s = 0;
      for (int v = 0; v < n; v++) {
        int u = mate[z(v)];
        if (u < 0 || u < v) continue;
        assert(mate[z(u)] == v);
        long long mx = 0;
        for (int i = 0; i < m; i++) if ((es[z(i)] == std::make_pair(u, v) || es[z(i)] == std::make_pair(v, u))) mx = std::max(mx, w[z(i)]);
        assert(mx > 0);
        s += mx;
      }
      assert(s == bestw);
    }
    {  // FLOW-12
      const int r = ri(1, 5), c = r + ri(0, 2);
      std::vector<std::vector<long long>> a(z(r), std::vector<long long>(z(c)));
      for (auto& row : a) for (auto& x : row) x = ri(-10, 10);
      std::vector<int> cols(z(c));
      std::iota(cols.begin(), cols.end(), 0);
      long long want = A::infinity<long long>();
      do {
        long long s = 0;
        for (int i = 0; i < r; i++) s += a[z(i)][z(cols[z(i)])];
        want = std::min(want, s);
      } while (std::next_permutation(cols.begin(), cols.end()));
      auto [cost, asg] = A::hungarian(a);
      assert(cost == want);
      std::set<int> used(asg.begin(), asg.end());
      assert(static_cast<int>(used.size()) == r);
      long long s = 0;
      for (int i = 0; i < r; i++) s += a[z(i)][z(asg[z(i)])];
      assert(s == want);
    }
    {  // FLOW-13
      const int k = ri(1, 5);
      std::vector<std::vector<int>> pa(z(k)), pb(z(k));
      for (auto& p : pa) { p.resize(z(k)); std::iota(p.begin(), p.end(), 0); std::shuffle(p.begin(), p.end(), mt); }
      for (auto& p : pb) { p.resize(z(k)); std::iota(p.begin(), p.end(), 0); std::shuffle(p.begin(), p.end(), mt); }
      auto ma = A::stable_matching(pa, pb);
      auto rank = [&](const std::vector<int>& p, int x) { return static_cast<int>(std::find(p.begin(), p.end(), x) - p.begin()); };
      std::vector<int> mb(z(k), -1);
      for (int i = 0; i < k; i++) mb[z(ma[z(i)])] = i;
      for (int i = 0; i < k; i++) for (int j = 0; j < k; j++) {
        // i と j が互いに今の相手より好むなら不安定
        bool ip = rank(pa[z(i)], j) < rank(pa[z(i)], ma[z(i)]);
        bool jp = rank(pb[z(j)], i) < rank(pb[z(j)], mb[z(j)]);
        assert(!(ip && jp));
      }
      // 左に最適: 全安定マッチングの中で各 i の相手が最良
      std::vector<int> perm(z(k));
      std::iota(perm.begin(), perm.end(), 0);
      do {
        bool stable = true;
        std::vector<int> inv(z(k));
        for (int i = 0; i < k; i++) inv[z(perm[z(i)])] = i;
        for (int i = 0; i < k && stable; i++) for (int j = 0; j < k; j++)
          if (rank(pa[z(i)], j) < rank(pa[z(i)], perm[z(i)]) && rank(pb[z(j)], i) < rank(pb[z(j)], inv[z(j)])) { stable = false; break; }
        if (stable) for (int i = 0; i < k; i++) assert(rank(pa[z(i)], ma[z(i)]) <= rank(pa[z(i)], perm[z(i)]));
      } while (std::next_permutation(perm.begin(), perm.end()));
    }
    {  // FLOW-14
      A::Graph<int> g(n);
      std::vector<int> p(z(n));
      std::iota(p.begin(), p.end(), 0);
      std::shuffle(p.begin(), p.end(), mt);
      std::set<std::pair<int, int>> ed;
      for (int i = 0; i < m; i++) {
        int a = ri(0, n - 1), b = ri(0, n - 1);
        if (a == b) continue;
        if (a > b) std::swap(a, b);
        g.add_edge(p[z(a)], p[z(b)]);
        ed.insert({p[z(a)], p[z(b)]});
      }
      auto paths = A::dag_path_cover(g);
      std::vector<int> seen(z(n), 0);
      for (auto& path : paths) {
        for (std::size_t i = 0; i < path.size(); i++) {
          seen[z(path[i])]++;
          if (i + 1 < path.size()) assert(ed.count({path[i], path[i + 1]}));
        }
      }
      for (int x : seen) assert(x == 1);
      // 最小性: 頂点数 - 二部マッチング（辺は推移閉包でない単純な被覆）を総当たりで確認
      int best2 = n;
      std::vector<std::pair<int, int>> el(ed.begin(), ed.end());
      const int me = static_cast<int>(el.size());
      for (int mask = 0; mask < (1 << me); mask++) {
        std::set<int> outs, ins;
        bool ok = true;
        for (int i = 0; i < me && ok; i++) if (mask >> i & 1) {
          if (!outs.insert(el[z(i)].first).second || !ins.insert(el[z(i)].second).second) ok = false;
        }
        if (ok) best2 = std::min(best2, n - __builtin_popcount(static_cast<unsigned>(mask)));
      }
      assert(static_cast<int>(paths.size()) == best2);
    }
  }
  {  // 例: A は仕事 1,2、B は仕事 1 のみ
    A::BipartiteMatching bm(2, 3);
    bm.add_edge(0, 1), bm.add_edge(0, 2), bm.add_edge(1, 1);
    assert(bm.solve() == 2 && bm.match_l[1] == 1 && bm.match_l[0] == 2);
  }
  return 0;
}
