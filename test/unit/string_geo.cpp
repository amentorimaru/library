#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <cmath>
#include <map>
#include <random>
#include <set>
#include <string>
#include <tuple>
#include <vector>

#include "../../cpp/include/geometry/circle.hpp"
#include "../../cpp/include/geometry/geometry.hpp"
#include "../../cpp/include/string/string_index.hpp"

namespace A = amentorimaru;
static std::mt19937_64 mt(3);
static int ri(int l, int r) { return static_cast<int>(mt() % static_cast<unsigned long long>(r - l + 1)) + l; }
static std::size_t z(long long x) { return static_cast<std::size_t>(x); }
using P = A::Point2<long long>;
using D = A::PointD;

static std::string rnd_str(int n, int sigma) {
  std::string s;
  for (int i = 0; i < n; i++) s += static_cast<char>('a' + ri(0, sigma - 1));
  return s;
}
static bool near(double a, double b, double e = 1e-6) { return std::abs(a - b) <= e * std::max(1.0, std::abs(b)); }

int main() {
  for (int t = 0; t < 300; t++) {  // INDEX-05..11
    int n = ri(0, 14), sg = ri(1, 3);
    std::string s = rnd_str(n, sg);
    std::set<std::string> subs;
    for (int i = 0; i < n; i++) for (int j = i + 1; j <= n; j++) subs.insert(s.substr(z(i), z(j - i)));
    assert(A::count_distinct_substrings(s) == static_cast<long long>(subs.size()));
    A::SuffixAutomaton sam(s);
    assert(sam.distinct_substrings() == static_cast<long long>(subs.size()));
    std::string q = rnd_str(ri(0, 4), sg + 1);
    assert(sam.contains(q) == (q.empty() || s.find(q) != std::string::npos));
    std::string u = rnd_str(ri(0, 10), sg);
    auto [len, end] = sam.longest_common_substring(u);
    int best = 0;
    for (int i = 0; i < static_cast<int>(u.size()); i++) for (int j = i + 1; j <= static_cast<int>(u.size()); j++)
      if (s.find(u.substr(z(i), z(j - i))) != std::string::npos) best = std::max(best, j - i);
    assert(len == best && (len == 0 || s.find(u.substr(z(end - len), z(len))) != std::string::npos));
    if (n > 0) {
      A::SubstringCompare sc(s);
      for (int k = 0; k < 20; k++) {
        int l1 = ri(0, n), r1 = ri(l1, n), l2 = ri(0, n), r2 = ri(l2, n);
        std::string a = s.substr(z(l1), z(r1 - l1)), b = s.substr(z(l2), z(r2 - l2));
        assert(sc.compare(l1, r1, l2, r2) == (a < b ? -1 : a == b ? 0 : 1));
      }
      A::SuffixTree<std::string> st(s);
      for (int k = 0; k < 10; k++) {
        std::string pat = rnd_str(ri(1, 4), sg);
        if (ri(0, 1)) { int l = ri(0, n - 1); pat = s.substr(z(l), z(ri(1, n - l))); }
        std::vector<int> want;
        for (int i = 0; i + static_cast<int>(pat.size()) <= n; i++) if (s.compare(z(i), pat.size(), pat) == 0) want.push_back(i);
        assert(st.occurrences(pat) == want);
      }
    }
    // 回文木
    A::PalindromicTree pt;
    std::set<std::string> pals;
    for (int i = 0; i < n; i++) {
      std::size_t before = pals.size();
      for (int l = 0; l <= i; l++) {
        std::string w = s.substr(z(l), z(i - l + 1));
        if (std::equal(w.begin(), w.end(), w.rbegin())) pals.insert(w);
      }
      bool nw = pt.add(s[z(i)]);
      assert(nw == (pals.size() > before));
      assert(pt.distinct() == static_cast<int>(pals.size()));
    }
    {
      auto tc = pt.total_counts();
      long long total = 0;
      for (std::size_t v = 2; v < tc.size(); v++) total += tc[v];
      long long want = 0;
      for (int i = 0; i < n; i++) for (int j = i + 1; j <= n; j++) {
        std::string w = s.substr(z(i), z(j - i));
        want += std::equal(w.begin(), w.end(), w.rbegin());
      }
      assert(total == want);
    }
    // Runs
    std::vector<std::tuple<int, int, int>> want_runs;
    for (int p = 1; p <= n / 2; p++)
      for (int l = 0; l < n; l++) {
        if (l > 0 && l + p < n + 1 && l - 1 + p < n && s[z(l - 1)] == s[z(l - 1 + p)]) continue;  // 左に伸びる
        int r = l + p;
        while (r < n && s[z(r)] == s[z(r - p)]) r++;
        if (r - l < 2 * p) continue;
        // 最小周期か
        bool minimal = true;
        for (int q2 = 1; q2 < p; q2++) {
          bool ok = true;
          for (int i = l + q2; i < r; i++) if (s[z(i)] != s[z(i - q2)]) { ok = false; break; }
          if (ok) { minimal = false; break; }
        }
        if (minimal) want_runs.push_back({p, l, r});
      }
    std::sort(want_runs.begin(), want_runs.end());
    want_runs.erase(std::unique(want_runs.begin(), want_runs.end()), want_runs.end());
    assert(A::runs(s) == want_runs);
    // Lyndon
    auto lf = A::lyndon_factorization(s);
    assert(lf.front() == 0 && lf.back() == n);
    std::string prev;
    for (std::size_t i = 0; i + 1 < lf.size(); i++) {
      std::string w = s.substr(z(lf[i]), z(lf[i + 1] - lf[i]));
      for (std::size_t k = 1; k < w.size(); k++) assert(w < w.substr(k));
      if (i > 0) assert(!(prev < w));
      prev = w;
    }
    // ワイルドカード
    std::string pat = rnd_str(ri(1, 4), sg);
    for (auto& c : pat) if (ri(0, 2) == 0) c = '?';
    std::string tx = s;
    for (auto& c : tx) if (ri(0, 4) == 0) c = '?';
    assert(A::wildcard_match(s, pat) == A::wildcard_match_fft(s, pat));
    std::vector<int> wf;
    for (int i = 0; i + static_cast<int>(pat.size()) <= n; i++) {
      bool ok = true;
      for (std::size_t j = 0; j < pat.size(); j++) ok &= pat[j] == '?' || tx[z(i) + j] == '?' || pat[j] == tx[z(i) + j];
      if (ok) wf.push_back(i);
    }
    assert(A::wildcard_match_fft(tx, pat) == wf);
  }
  // GEO
  for (int t = 0; t < 300; t++) {
    int n = ri(1, 30);
    std::vector<P> ps(z(n));
    for (auto& p : ps) p = {ri(-10, 10), ri(-10, 10)};
    // 偏角ソート
    auto ord = A::arg_sort(ps);
    for (std::size_t i = 0; i + 1 < ord.size(); i++) {
      auto a = ps[z(ord[i])], b = ps[z(ord[i + 1])];
      double x = std::atan2(static_cast<double>(a.y), static_cast<double>(a.x)), y = std::atan2(static_cast<double>(b.y), static_cast<double>(b.x));
      assert(x <= y + 1e-12);
    }
    // 凸包と内外判定
    auto h = A::convex_hull(ps);
    for (std::size_t i = 0; i < h.size() && h.size() >= 3; i++) assert(A::orientation(h[i], h[(i + 1) % h.size()], h[(i + 2) % h.size()]) > 0);
    if (h.size() >= 3) {
      for (auto& p : ps) assert(A::point_in_convex(h, p) >= 1 && A::point_in_polygon(h, p) >= 1);
      for (int k = 0; k < 30; k++) {
        P q{ri(-12, 12), ri(-12, 12)};
        assert(A::point_in_convex(h, q) == A::point_in_polygon(h, q));
      }
      // 直径
      auto [d2, i, j] = A::convex_diameter(h);
      long long best = 0;
      for (auto& a : ps) for (auto& b : ps) best = std::max(best, A::norm2(a - b));
      assert(d2 == best && A::norm2(h[z(i)] - h[z(j)]) == best);
      // Pick
      auto [in, bd] = A::lattice_points(h);
      long long cin = 0, cbd = 0;
      for (int x = -11; x <= 11; x++) for (int y = -11; y <= 11; y++) {
        int r = A::point_in_polygon(h, P{x, y});
        cin += r == 2, cbd += r == 1;
      }
      assert(in == cin && bd == cbd);
      // Minkowski 和
      std::vector<P> qs(z(ri(1, 8)));
      for (auto& p : qs) p = {ri(-5, 5), ri(-5, 5)};
      auto h2 = A::convex_hull(qs);
      if (h2.size() >= 3) {
        std::vector<P> sums;
        for (auto& a : h) for (auto& b : h2) sums.push_back(a + b);
        auto want = A::convex_hull(sums);
        assert(A::minkowski_sum(h, h2) == want);
      }
      // 凸多角形の切断
      P a{ri(-10, 10), ri(-10, 10)}, b{ri(-10, 10), ri(-10, 10)};
      if (!(a == b)) {
        auto cut = A::convex_cut(h, a, b);
        double area = cut.size() >= 3 ? A::polygon_area(cut) : 0.0;
        // 格子で面積を近似せず、元の面積 = 左側 + 右側 で確かめる
        auto cut2 = A::convex_cut(h, b, a);
        double area2 = cut2.size() >= 3 ? A::polygon_area(cut2) : 0.0;
        assert(near(area + area2, A::polygon_area(h), 1e-9));
        for (auto& p : cut) assert(A::orientation(A::to_double(a), A::to_double(b), p) >= 0);
      }
    }
    if (n >= 2) {
      auto [cd, ci, cj] = A::closest_pair(ps);
      long long best = 1LL << 60;
      for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) best = std::min(best, A::norm2(ps[z(i)] - ps[z(j)]));
      assert(cd == best && ci != cj && A::norm2(ps[z(ci)] - ps[z(cj)]) == best);
    }
    // 線分
    P a{ri(-5, 5), ri(-5, 5)}, b{ri(-5, 5), ri(-5, 5)}, c{ri(-5, 5), ri(-5, 5)}, d{ri(-5, 5), ri(-5, 5)};
    if (!(a == b) && !(c == d)) {
      // 格子上の細かい点で交差を確かめる（線分上の有理点 k/60 を列挙）
      auto on = [](P u, P v, long long x60, long long y60) {
        long long ux = u.x * 60, uy = u.y * 60, vx = v.x * 60, vy = v.y * 60;
        long long cr = (vx - ux) * (y60 - uy) - (vy - uy) * (x60 - ux);
        return cr == 0 && std::min(ux, vx) <= x60 && x60 <= std::max(ux, vx) && std::min(uy, vy) <= y60 && y60 <= std::max(uy, vy);
      };
      bool any = false;
      for (int k = 0; k <= 60 && !any; k++) {
        long long x = a.x * 60 + (b.x - a.x) * k, y = a.y * 60 + (b.y - a.y) * k;
        if (on(c, d, x, y)) any = true;
      }
      auto si = A::segment_intersection(a, b, c, d);
      bool inter = A::segments_intersect(a, b, c, d);
      if (any) assert(inter);
      assert((si.kind > 0) == inter);
      if (si.kind >= 1) assert(A::dist_point_segment(si.p, A::to_double(a), A::to_double(b)) < 1e-9 && A::dist_point_segment(si.p, A::to_double(c), A::to_double(d)) < 1e-9);
      double dd = A::dist_segment_segment(a, b, c, d);
      double bf = 1e18;
      for (int k = 0; k <= 400; k++) {
        D p = A::to_double(a) + (A::to_double(b) - A::to_double(a)) * (k / 400.0);
        bf = std::min(bf, A::dist_point_segment(p, A::to_double(c), A::to_double(d)));
      }
      assert(dd <= bf + 1e-9 && (inter ? dd == 0 : dd > 0));
      auto pr = A::projection(c, a, b);
      assert(std::abs(A::dot(pr - A::to_double(c), A::to_double(b) - A::to_double(a))) < 1e-9);
      auto rf = A::reflection(c, a, b);
      assert(A::abs((rf + A::to_double(c)) / 2.0 - pr) < 1e-9);
    }
  }
  // CIRCLE
  for (int t = 0; t < 300; t++) {
    A::Circle c1{{static_cast<double>(ri(-5, 5)), static_cast<double>(ri(-5, 5))}, static_cast<double>(ri(1, 5))};
    A::Circle c2{{static_cast<double>(ri(-5, 5)), static_cast<double>(ri(-5, 5))}, static_cast<double>(ri(1, 5))};
    int rel = A::circle_relation(c1, c2);
    auto cc = A::circle_circle_intersection(c1, c2);
    if (rel == -1) assert(!cc);
    else {
      std::size_t want = rel == 2 ? 2 : (rel == 1 || rel == 3) ? 1 : 0;
      assert(cc->size() == want);
      for (auto& p : *cc) assert(near(A::abs(p - c1.c), c1.r) && near(A::abs(p - c2.c), c2.r));
      auto tg = A::common_tangents(c1, c2);
      std::size_t wt = rel == 4 ? 4 : rel == 3 ? 3 : rel == 2 ? 2 : rel == 1 ? 1 : 0;
      assert(tg->size() == wt);
      for (auto& [p, q] : *tg) {
        assert(near(A::abs(p - c1.c), c1.r));
        assert(near(A::dist_point_line(c1.c, p, q), c1.r) && near(A::dist_point_line(c2.c, p, q), c2.r));
      }
    }
    // 共通部分面積をモンテカルロではなく格子積分で確かめる
    double area = A::circle_intersection_area(c1, c2), grid = 0;
    const int G = 400;
    double lo = -10, hi = 10, h = (hi - lo) / G;
    for (int i = 0; i < G; i++) for (int j = 0; j < G; j++) {
      D p{lo + (i + 0.5) * h, lo + (j + 0.5) * h};
      if (A::abs(p - c1.c) < c1.r && A::abs(p - c2.c) < c2.r) grid += h * h;
    }
    assert(std::abs(area - grid) < 0.5);
    D a{static_cast<double>(ri(-5, 5)), static_cast<double>(ri(-5, 5))}, b{static_cast<double>(ri(-5, 5)), static_cast<double>(ri(-5, 5))};
    if (!(a == b)) {
      auto cl = A::circle_line_intersection(c1, a, b);
      for (auto& p : cl) assert(near(A::abs(p - c1.c), c1.r) && A::dist_point_line(p, a, b) < 1e-9);
      double dl = A::dist_point_line(c1.c, a, b);
      assert(cl.size() == (A::sgn(dl - c1.r) > 0 ? 0u : A::sgn(dl - c1.r) == 0 ? 1u : 2u));
    }
    D p{static_cast<double>(ri(-9, 9)), static_cast<double>(ri(-9, 9))};
    for (auto& q : A::tangent_points(c1, p)) assert(near(A::abs(q - c1.c), c1.r) && std::abs(A::dot(q - c1.c, q - p)) < 1e-6);
    D x{static_cast<double>(ri(-5, 5)), static_cast<double>(ri(-5, 5))}, y{static_cast<double>(ri(-5, 5)), static_cast<double>(ri(-5, 5))},
        w{static_cast<double>(ri(-5, 5)), static_cast<double>(ri(-5, 5))};
    if (A::orientation(x, y, w) != 0) {
      D o = A::circumcenter(x, y, w);
      assert(near(A::abs(o - x), A::abs(o - y)) && near(A::abs(o - x), A::abs(o - w)));
      auto ic = A::incircle(x, y, w);
      assert(near(A::dist_point_line(ic.c, x, y), ic.r) && near(A::dist_point_line(ic.c, y, w), ic.r) && near(A::dist_point_line(ic.c, w, x), ic.r));
      D hh = A::orthocenter(x, y, w);
      assert(std::abs(A::dot(hh - x, y - w)) < 1e-6 && std::abs(A::dot(hh - y, w - x)) < 1e-6);
    }
    // 最小包含円
    std::vector<D> pts(z(ri(1, 20)));
    for (auto& q : pts) q = {static_cast<double>(ri(-10, 10)), static_cast<double>(ri(-10, 10))};
    auto mec = A::min_enclosing_circle(pts);
    for (auto& q : pts) assert(A::abs(q - mec.c) <= mec.r + 1e-6);
    // 最適性：中心を少し動かすと半径が増える
    for (auto dv : {D{1e-3, 0}, D{-1e-3, 0}, D{0, 1e-3}, D{0, -1e-3}}) {
      double r2 = 0;
      for (auto& q : pts) r2 = std::max(r2, A::abs(q - (mec.c + dv)));
      assert(r2 >= mec.r - 1e-9);
    }
    // 半平面共通部分（格子点で確かめる）
    std::vector<std::pair<D, D>> hs;
    for (int k = 0; k < ri(0, 5); k++) {
      D u{static_cast<double>(ri(-5, 5)), static_cast<double>(ri(-5, 5))}, v{static_cast<double>(ri(-5, 5)), static_cast<double>(ri(-5, 5))};
      if (!(u == v)) hs.push_back({u, v});
    }
    std::vector<D> box{{-6, -6}, {6, -6}, {6, 6}, {-6, 6}};
    auto hp = A::half_plane_intersection(box, hs);
    for (int i = -6; i <= 6; i++) for (int j = -6; j <= 6; j++) {
      D q{i + 0.5, j + 0.25};
      if (q.x > 6 || q.y > 6) continue;
      bool in = true;
      for (auto& [u, v] : hs) in &= A::orientation(u, v, q) > 0;
      if (in) assert(hp.size() >= 3 && A::point_in_polygon(hp, q) >= 1);
    }
  }
  // Delaunay と Voronoi
  for (int t = 0; t < 200; t++) {
    int n = ri(3, 25);
    std::set<std::pair<long long, long long>> used;
    std::vector<P> ps;
    int R = t % 2 ? 4 : 1000;
    while (static_cast<int>(ps.size()) < n) {
      P p{ri(-R, R), ri(-R, R)};
      if (used.insert({p.x, p.y}).second) ps.push_back(p);
      if (static_cast<int>(used.size()) == (2 * R + 1) * (2 * R + 1)) break;
    }
    n = static_cast<int>(ps.size());
    bool col = true;
    for (int i = 2; i < n; i++) col &= A::orientation(ps[0], ps[1], ps[z(i)]) == 0;
    if (col) continue;
    auto tri = A::delaunay(ps);
    auto h = A::convex_hull(ps, true);
    // 三角形数 = 2n - 2 - (凸包上の点数)
    assert(static_cast<int>(tri.size()) == 2 * n - 2 - static_cast<int>(h.size()));
    long long area = 0;
    for (auto& tr : tri) {
      P a = ps[z(tr[0])], b = ps[z(tr[1])], c = ps[z(tr[2])];
      long long cr = A::cross(b - a, c - a);
      assert(cr > 0);
      area += cr;
      // 外接円の内部に他の点が無い
      for (auto& q : ps) {
        __int128 ax = a.x - q.x, ay = a.y - q.y, bx = b.x - q.x, by = b.y - q.y, cx = c.x - q.x, cy = c.y - q.y;
        __int128 det = (ax * ax + ay * ay) * (bx * cy - by * cx) - (bx * bx + by * by) * (ax * cy - ay * cx) + (cx * cx + cy * cy) * (ax * by - ay * bx);
        assert(det <= 0);
      }
    }
    assert(area == std::abs(A::polygon_area2(A::convex_hull(ps))));
    auto cells = A::voronoi(ps, D{-2000, -2000}, D{2000, 2000});
    for (int k = 0; k < 50; k++) {
      D q{static_cast<double>(ri(-R, R)) + 0.37, static_cast<double>(ri(-R, R)) + 0.11};
      int best = 0;
      for (int i = 1; i < n; i++) if (A::norm2(A::to_double(ps[z(i)]) - q) < A::norm2(A::to_double(ps[z(best)]) - q)) best = i;
      assert(A::point_in_polygon(cells[z(best)], q) >= 1);
    }
  }
  {  // CIRCLE-12 / 13 / 14
    for (int t = 0; t < 100; t++) {
      P a{ri(-9, 9), ri(-9, 9)}, b{ri(-9, 9), ri(-9, 9)};
      auto ca = A::to_chebyshev(a), cb = A::to_chebyshev(b);
      assert(std::abs(a.x - b.x) + std::abs(a.y - b.y) == std::max(std::abs(ca.x - cb.x), std::abs(ca.y - cb.y)));
    }
    A::Point3<long long> u{1, 2, 3}, v{4, 5, 6};
    auto w = A::cross3(u, v);
    assert(A::dot3(w, u) == 0 && A::dot3(w, v) == 0 && w.x == -3 && w.y == 6 && w.z == -3);
    for (int t = 0; t < 100; t++) {
      std::vector<A::Point3<long long>> ps;
      std::set<std::tuple<long long, long long, long long>> used;
      int n = ri(4, 15);
      while (static_cast<int>(ps.size()) < n) {
        A::Point3<long long> p{ri(-20, 20), ri(-20, 20), ri(-20, 20)};
        if (used.insert({p.x, p.y, p.z}).second) ps.push_back(p);
      }
      // 一般位置でないものは飛ばす（4 点同一平面）
      bool general = true;
      for (int i = 0; i < n && general; i++) for (int j = i + 1; j < n && general; j++) for (int k = j + 1; k < n && general; k++) {
        auto nr = A::cross3(ps[z(j)] - ps[z(i)], ps[z(k)] - ps[z(i)]);
        if (nr.x == 0 && nr.y == 0 && nr.z == 0) general = false;
        for (int l = k + 1; l < n && general; l++) if (A::dot3(nr, ps[z(l)] - ps[z(i)]) == 0) general = false;
      }
      if (!general) continue;
      auto fs = A::convex_hull3d(ps);
      // 各面は外向き：全点が面の裏側
      for (auto& f : fs) {
        auto nr = A::cross3(ps[z(f[1])] - ps[z(f[0])], ps[z(f[2])] - ps[z(f[0])]);
        for (auto& q : ps) assert(A::dot3(nr, q - ps[z(f[0])]) <= 0);
      }
      // Euler: F = 2V - 4（一般位置の凸包の頂点数 V）
      std::set<int> vs;
      for (auto& f : fs) vs.insert(f.begin(), f.end());
      assert(static_cast<int>(fs.size()) == 2 * static_cast<int>(vs.size()) - 4);
    }
  }
  // GEO-01・03・10・13：実数点の整列は厳密弱順序（NEXT.md 第2回 3）
  {
    std::vector<D> base{{0, 2}, {0.75e-9, 1}, {1.5e-9, 0}};
    // 比較の循環がない：ちょうど 1 つの順序だけが成り立ち、推移的
    for (auto& p : base)
      for (auto& q : base)
        for (auto& r : base) {
          assert(!(p < p));
          if (p < q && q < r) assert(p < r);
          if (p < q) assert(!(q < p));
        }
    std::vector<int> perm{0, 1, 2};
    std::vector<D> want;
    do {
      std::vector<D> v;
      for (int i : perm) v.push_back(base[z(i)]);
      std::sort(v.begin(), v.end());
      if (want.empty()) want = v;
      for (std::size_t i = 0; i < 3; i++) assert(v[i].x == want[i].x && v[i].y == want[i].y);
    } while (std::next_permutation(perm.begin(), perm.end()));
    assert(want[0].x == 0 && want[1].x == 0.75e-9 && want[2].x == 1.5e-9);  // x の厳密な昇順
    // 凸包・最近点対・偏角順：近接点・同一点・同じ向き
    std::vector<D> pts{{0, 0}, {1, 0}, {1, 1}, {0, 1}, {0, 0}, {1e-12, 1e-12}, {0.5, 0.5}, {1, 1 + 1e-12}, {0.75e-9, 1}, {1.5e-9, 0}};
    for (int it = 0; it < 50; it++) {
      std::shuffle(pts.begin(), pts.end(), mt);
      auto h = A::convex_hull(pts);
      assert(h.size() == 4);
      assert(near(A::polygon_area(h), 1.0, 1e-6));
      auto [d2, i, j] = A::closest_pair(pts);
      assert(d2 == 0 && i != j && pts[z(i)].x == pts[z(j)].x && pts[z(i)].y == pts[z(j)].y);
    }
    std::vector<D> dirs{{1, 1}, {2, 2}, {-1, 0}, {1, 0}, {0, -1}, {-1, -1e-12}, {0, 0}, {3, 3}, {1, 1 + 1e-15}};
    for (int it = 0; it < 30; it++) {
      std::shuffle(dirs.begin(), dirs.end(), mt);
      auto ord = A::arg_sort(dirs);
      for (std::size_t k = 0; k + 1 < ord.size(); k++) {
        auto ang = [&](const D& p) { return p.x == 0 && p.y == 0 ? 0.0 : std::atan2(p.y + 0.0, p.x); };
        assert(ang(dirs[z(ord[k])]) <= ang(dirs[z(ord[k + 1])]));
      }
    }
    // review-round2 GEO-11：辺上の点を残した凸包での内外判定（始点をずらしても一般多角形の判定と一致）
    {
      std::vector<P> sq{{0, 0}, {1, 0}, {2, 0}, {2, 2}, {0, 2}, {0, 1}};
      auto h = A::convex_hull(sq, true);
      assert(h.size() == 6);
      assert(A::point_in_convex(h, P{1, 0}) == 1 && A::point_in_convex(h, P{0, 3}) == 0);
      for (int it = 0; it < 300; it++) {
        // 辺上に点を置いた凸多角形（格子上の長方形・三角形）を作り、始点を回す
        int w = ri(1, 4), hh = ri(1, 4);
        std::vector<P> poly;
        if (it % 2) {
          for (int x = 0; x < w; x++) poly.push_back({x, 0});
          for (int y = 0; y < hh; y++) poly.push_back({w, y});
          for (int x = w; x > 0; x--) poly.push_back({x, hh});
          for (int y = hh; y > 0; y--) poly.push_back({0, y});
        } else {
          for (int x = 0; x < w; x++) poly.push_back({x, 0});  // (0,0)-(w,0)-(0,w) の三角形
          for (int t = 0; t < w; t++) poly.push_back({w - t, t});
          for (int y = w; y > 0; y--) poly.push_back({0, y});
        }
        std::rotate(poly.begin(), poly.begin() + ri(0, static_cast<int>(poly.size()) - 1), poly.end());
        for (int q = 0; q < 30; q++) {
          P p{ri(-1, 5), ri(-1, 5)};
          assert(A::point_in_convex(poly, p) == A::point_in_polygon(poly, p));
        }
      }
    }
    // review-round2 GEO-12：一直線上の凸包の直径
    {
      for (auto dir : std::vector<P>{{1, 0}, {0, 1}, {1, 1}, {2, -3}})
        for (int n = 1; n <= 6; n++) {
          std::vector<P> line;
          for (int i = 0; i < n; i++) line.push_back({dir.x * i, dir.y * i});
          std::shuffle(line.begin(), line.end(), mt);
          auto h = A::convex_hull(line, true);
          auto [d2, i, j] = A::convex_diameter(h);
          long long best = 0;
          for (auto& u : h)
            for (auto& v : h) best = std::max(best, A::norm2(u - v));
          assert(d2 == best && A::norm2(h[z(i)] - h[z(j)]) == best);
        }
      for (int it = 0; it < 300; it++) {
        std::vector<P> ps;
        const int n = ri(1, 12);
        for (int i = 0; i < n; i++) ps.push_back({ri(0, 3), ri(0, 3)});
        auto h = A::convex_hull(ps, true);
        auto [d2, i, j] = A::convex_diameter(h);
        long long best = 0;
        for (auto& u : h)
          for (auto& v : h) best = std::max(best, A::norm2(u - v));
        assert(d2 == best && A::norm2(h[z(i)] - h[z(j)]) == best);
      }
    }
    // review-round2 GEO-13：同一点が多数あっても O(n log n)、距離 0 と異なる 2 添字
    {
      std::vector<P> same(200000, P{1, 2});
      auto [d0, i0, j0] = A::closest_pair(same);
      assert(d0 == 0 && i0 != j0);
      std::vector<P> part;
      for (int i = 0; i < 100000; i++) part.push_back({i % 1000, i / 1000});  // 10 万の異なる点
      for (int i = 0; i < 100000; i++) part.push_back({500, 50});             // 1 点に 10 万の重複
      std::shuffle(part.begin(), part.end(), mt);
      auto [d1, i1, j1] = A::closest_pair(part);
      assert(d1 == 0 && i1 != j1 && part[z(i1)] == part[z(j1)]);
      std::vector<D> near{{0, 0}, {1e-12, 0}, {5, 5}};
      auto [d2, i2, j2] = A::closest_pair(near);
      assert(d2 > 0 && d2 < 1e-20 && i2 != j2);  // 近似一致は距離 0 にしない
    }
    // 整数点の偏角順は従来どおり（同じ向きは元の順）
    std::vector<P> ip{{2, 2}, {1, 1}, {-1, 0}, {1, 0}, {0, -1}};
    auto io = A::arg_sort(ip);
    assert((io == std::vector<int>{4, 3, 0, 1, 2}));
  }
  return 0;
}
