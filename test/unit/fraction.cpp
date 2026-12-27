#undef NDEBUG
// INT-13 Fraction<T>（math/fraction.hpp）と、幾何の座標に有理数を使う場合
#include <cassert>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <random>
#include <sstream>
#include <type_traits>
#include <unordered_set>
#include <vector>

#include "../../cpp/include/geometry/geometry.hpp"
#include "../../cpp/include/math/fraction.hpp"
#include "../../cpp/include/math/integer.hpp"
#include "fraction_extremes.hpp"

#include <csignal>
#include <sys/wait.h>
#include <unistd.h>

namespace A = amentorimaru;
using F = A::Fraction<>;
using i128 = __int128;

static std::mt19937_64 mt(20261226);
static long long rl(long long lo, long long hi) { return lo + static_cast<long long>(mt() % static_cast<std::uint64_t>(hi - lo + 1)); }

// 素朴な基準：i128 の (n, d) を約分して比べる
struct Ref {
  i128 n, d;
};
static i128 g128(i128 a, i128 b) {
  if (a < 0) a = -a;
  while (b) {
    i128 t = a % b;
    a = b, b = t;
  }
  return a;
}
static Ref red(i128 n, i128 d) {
  if (d < 0) n = -n, d = -d;
  i128 g = g128(n, d);
  return {n / g, d / g};
}
static bool same(const F& a, Ref r) { return a.num == r.n && a.den == r.d; }

static void basics() {
  static_assert(std::is_same_v<decltype(F(1)), A::Fraction<long long>>);
  static_assert(std::is_same_v<decltype(A::Fraction(3, 4)), A::Fraction<long long>>);
  static_assert(std::is_same_v<decltype(A::Fraction(3)), A::Fraction<long long>>);
  static_assert(std::is_same_v<decltype(A::Fraction(i128(3), 4)), A::Fraction<i128>>);
  static_assert(std::is_same_v<A::Rational, A::Fraction<long long>>);
  {
    A::Fraction f1(5);
    A::Fraction f2 = f1;
    A::Fraction f3(f1);
    static_assert(std::is_same_v<decltype(f2), F> && std::is_same_v<decltype(f3), F>);
  }
  constexpr F c = F(6, -4) + F(1, 3);  // constexpr で使える
  static_assert(c.num == -7 && c.den == 6);

  F a(6, -4), b(1, 3);
  assert(a.num == -3 && a.den == 2);
  assert(a + b == F(-7, 6) && a - b == F(-11, 6) && a * b == F(-1, 2) && a / b == F(-9, 2));
  assert(F(0, -5) == F(0) && F(0, 5).den == 1 && F(2, 4) == F(1, 2));
  assert(a < b && b > a && a <= a && a >= a && a != b && a < 0 && 0 < b && b < 1);
  assert(a + 1 == F(-1, 2) && 2 * b == F(2, 3) && 1 / b == 3);
  assert(-a == F(3, 2) && abs(a) == F(3, 2) && a.inv() == F(-2, 3) && F(-5).inv() == F(-1, 5));
  assert(a.sign() == -1 && F(0).sign() == 0 && b.sign() == 1);
  // floor / ceil / 四捨五入
  assert(F(7, 2).floor() == 3 && F(7, 2).ceil() == 4 && F(-7, 2).floor() == -4 && F(-7, 2).ceil() == -3);
  assert(F(6, 2).floor() == 3 && F(-6, 2).ceil() == -3 && F(5, 2).round_half_up() == 3 && F(-5, 2).round_half_up() == -2);
  assert(F(-7, 3).round_half_up() == -2 && F(-8, 3).round_half_up() == -3);
  // pow、mediant、++/--
  assert(pow(F(2, 3), 3) == F(8, 27) && pow(F(2, 3), -2) == F(9, 4) && pow(F(5, 7), 0) == 1 && pow(F(-1, 2), 5) == F(-1, 32));
  assert(mediant(F(1, 2), F(2, 3)) == F(3, 5));
  F x(1, 3);
  assert(++x == F(4, 3) && x-- == F(4, 3) && x == F(1, 3));
  x += F(1, 6), x *= 4, x -= 1, x /= F(1, 2);
  assert(x == 2);
  // 浮動小数点
  assert(static_cast<double>(F(1, 4)) == 0.25 && F(-3, 8).to<long double>() == -0.375L);
  // normalize（num・den を直接変えたあと）
  F y;
  y.num = 10, y.den = -4;
  y.normalize();
  assert(y == F(-5, 2));
  // 入出力
  std::ostringstream os;
  os << F(-3, 6) << ' ' << F(4) << ' ' << to_string(F(4), true) << ' ' << to_string(F(-1, 3), true);
  assert(os.str() == "-1/2 4/1 4 -1/3");
  std::istringstream is("3/-6 7 -10/4 +2/8");
  F r1, r2, r3, r4;
  is >> r1 >> r2 >> r3 >> r4;
  assert(r1 == F(-1, 2) && r2 == 7 && r3 == F(-5, 2) && r4 == F(1, 4));
  // ハッシュ
  std::unordered_set<F> st{F(1, 2), F(2, 4), F(-1, 2), F(3)};
  assert(st.size() == 3 && st.count(F(6, 12)) && st.count(F(-2, 4)));
}

// 中間で long long を超えても、結果が収まれば正しい
static void overflow_boundaries() {
  const long long M = LLONG_MAX;
  assert(F(1, 1LL << 62) + F(1, 1LL << 62) == F(1, 1LL << 61));
  assert(F(M, 3) * F(3, M) == 1 && F(M - 1, M) * F(M, M - 1) == 1);
  assert(F(M, M - 1) - F(1, M - 1) == 1);
  // 比較は丸めない（double では区別できない）
  assert(!(F(M - 1, M) < F(M - 2, M - 1)) && F(M - 2, M - 1) < F(M - 1, M));
  assert(F(1000000000000LL, 3) > F(999999999999LL, 3));
  assert(F(LLONG_MIN + 1, M) == F(-1) && F(LLONG_MIN, 2) == F(LLONG_MIN / 2));
  // 2 つの大きい分母の和（積は収まらないが、約分後は収まる）
  const long long p = 1000000007, q = 998244353;
  assert(F(1, p * 4) + F(1, p * 4) == F(1, p * 2));
  assert(F(1, p * q) * F(p, 1) == F(1, q));
  // 128 bit
  using G = A::Fraction<i128>;
  const i128 big = static_cast<i128>(1) << 100;
  assert(G(big, 3) * G(3, big) == 1 && G(1, big) + G(1, big) == G(1, big / 2));
  assert(G(big - 1, big) < G(big, big + 1) && G(-big, big + 1) < G(-(big - 1), big));
  assert(G(big + 1, big) > 1 && G(-big - 1, big) < -1 && G(big, big) == 1);
  std::ostringstream os;
  os << G(-big, 3);
  assert(os.str() == "-1267650600228229401496703205376/3");
}

static void random_vs_ref() {
  for (int t = 0; t < 200000; t++) {
    const long long R = t % 3 == 0 ? 20 : t % 3 == 1 ? 1000000 : 2000000000LL;  // 和の分子 2R³ 程度が long long に収まる範囲
    long long an = rl(-R, R), ad = rl(1, R), bn = rl(-R, R), bd = rl(1, R);
    if (t % 7 == 0) ad = -ad;
    F a(an, ad), b(bn, bd);
    const Ref ra = red(an, ad), rb = red(bn, bd);
    assert(same(a, ra) && same(b, rb));
    assert(same(a + b, red(ra.n * rb.d + rb.n * ra.d, ra.d * rb.d)));
    assert(same(a - b, red(ra.n * rb.d - rb.n * ra.d, ra.d * rb.d)));
    assert(same(a * b, red(ra.n * rb.n, ra.d * rb.d)));
    if (bn != 0) assert(same(a / b, red(ra.n * rb.d, ra.d * rb.n)));
    const i128 l = ra.n * rb.d, r = rb.n * ra.d;
    assert((a < b) == (l < r) && (a == b) == (l == r) && (a > b) == (l > r) && (a <= b) == (l <= r));
    // floor / ceil
    i128 fl = ra.n / ra.d;
    if (ra.n % ra.d != 0 && ra.n < 0) fl--;
    assert(a.floor() == fl && a.ceil() == (ra.n % ra.d == 0 ? fl : fl + 1));
    // 128 bit 版の連分数比較が 64 bit 版と一致
    using G = A::Fraction<i128>;
    assert(compare(G(an, ad), G(bn, bd)) == compare(a, b));
  }
  // 連分数比較：近い大きな分数
  using G = A::Fraction<i128>;
  for (int t = 0; t < 20000; t++) {
    i128 d1 = static_cast<i128>(mt() >> 2) * static_cast<i128>(mt() >> 30) + 1, d2 = d1 + static_cast<i128>(mt() % 5);
    i128 n1 = d1 * 3 + static_cast<i128>(mt() % 1000) - 500, n2 = d2 * 3 + static_cast<i128>(mt() % 1000) - 500;
    if (t & 1) n1 = -n1, n2 = -n2;
    // n1/d1 と n2/d2 の差の符号を 256 bit 相当で：|n|, d < 2^95 程度なので積は 2^190 に及ぶ。
    // 代わりに差を分解： n1 d2 − n2 d1 = (n1 − k d1) d2 − (n2 − k d2) d1（k = ±3 で括弧内が小さい）
    const i128 k = (t & 1) ? -3 : 3;
    const i128 s = (n1 - k * d1) * d2 - (n2 - k * d2) * d1;
    const int want = s < 0 ? -1 : s > 0 ? 1 : 0;
    assert(compare(G(n1, d1), G(n2, d2)) == want);
  }
}

// 幾何：有理数座標でも整数版と同じく厳密に判定する（review-round3 の GEO-11・12 を実数ではなく有理数で）
static void geometry_with_fraction() {
  using P = A::Point2<F>;
  {  // GEO-11：(0,0), (1e−8,0), (1,0), (1,1), (0,1) を辺上の点を残して凸包にし、(0.5, 0.05) を全始点で問い合わせる
    std::vector<P> ps{{0, 0}, {F(1, 100000000), 0}, {1, 0}, {1, 1}, {0, 1}};
    auto h = A::convex_hull(ps, true);
    assert(h.size() == 5);
    const P q{F(1, 2), F(1, 20)};
    for (std::size_t s = 0; s < h.size(); s++) {
      std::vector<P> r(h.begin() + static_cast<long>(s), h.end());
      r.insert(r.end(), h.begin(), h.begin() + static_cast<long>(s));
      assert(A::point_in_convex(r, q) == 2 && A::point_in_polygon(r, q) == 2);
      // 境界・延長線上・外側
      for (P z : {P{F(1, 2), 0}, P{F(1, 200000000), 0}, P{2, 0}, P{F(1, 2), F(-1, 1000000000)}, P{1, 1}, P{0, F(1, 2)}, P{F(1, 3), F(1, 3)}})
        assert(A::point_in_convex(r, z) == A::point_in_polygon(r, z));
    }
  }
  {  // GEO-12：(i/10^5, 0) i = 0..100 を辺上の点を残して凸包に
    std::vector<P> ps;
    for (int i = 0; i <= 100; i++) ps.push_back({F(i, 100000), 0});
    auto h = A::convex_hull(ps, true);
    auto [d, i, j] = A::convex_diameter(h);
    assert(d == F(1, 1000000));
    assert(((h[static_cast<std::size_t>(i)] == ps[0] && h[static_cast<std::size_t>(j)] == ps[100]) ||
            (h[static_cast<std::size_t>(j)] == ps[0] && h[static_cast<std::size_t>(i)] == ps[100])));
    // 斜め・縮尺違い
    for (long long sc : {1LL, 1000LL, 1000000000LL}) {
      std::vector<P> qs;
      for (int k = 0; k <= 50; k++) qs.push_back({F(k, sc), F(2 * k, 3 * sc)});
      auto hh = A::convex_hull(qs, true);
      auto [dd, a, b] = A::convex_diameter(hh);
      assert(dd == F(50 * 50, sc * sc) + F(100 * 100, 9 * sc * sc));
      assert(a != b);
    }
  }
  {  // 整数座標と同じ答え（ランダム、座標を 1/7 倍）
    for (int t = 0; t < 200; t++) {
      std::vector<A::Point2<long long>> pi;
      std::vector<P> pf;
      int n = static_cast<int>(rl(1, 30));
      for (int k = 0; k < n; k++) {
        long long x = rl(-20, 20), y = rl(-20, 20);
        pi.push_back({x, y});
        pf.push_back({F(x, 7), F(y, 7)});
      }
      auto hi = A::convex_hull(pi);
      auto hf = A::convex_hull(pf);
      assert(hi.size() == hf.size());
      for (std::size_t k = 0; k < hi.size(); k++) assert(F(hi[k].x, 7) == hf[k].x && F(hi[k].y, 7) == hf[k].y);
      assert(A::polygon_area2(hf) == F(A::polygon_area2(hi), 49));
      auto ai = A::arg_sort(pi), af = A::arg_sort(pf);
      assert(ai == af);
      if (n >= 2) {
        auto [d1, x1, y1] = A::closest_pair(pi);
        auto [d2, x2, y2] = A::closest_pair(pf);
        assert(F(d1, 49) == d2);
        (void)x1, (void)y1, (void)x2, (void)y2;
      }
      if (hi.size() >= 3) {
        auto [e1, u1, v1] = A::convex_diameter(hi);
        auto [e2, u2, v2] = A::convex_diameter(hf);
        assert(F(e1, 49) == e2);
        (void)u1, (void)v1, (void)u2, (void)v2;
        for (int k = 0; k < 20; k++) {
          long long x = rl(-25, 25), y = rl(-25, 25);
          assert(A::point_in_convex(hf, P{F(x, 7), F(y, 7)}) == A::point_in_convex(hi, A::Point2<long long>{x, y}));
        }
      }
    }
  }
  {  // 線分の交差・向き
    P a{0, 0}, b{1, 1}, c{0, 1}, d{1, 0};
    assert(A::segments_intersect(a, b, c, d) && A::orientation(a, b, c) == 1 && A::ccw(a, b, P{F(1, 2), F(1, 2)}) == 0);
    assert(A::lines_parallel(a, b, P{F(1, 3), 0}, P{F(4, 3), 1}));
  }
}

// 結果を T で表せない操作は assert で止まる（子プロセスで確かめる）
template <typename Fn>
static void expect_abort(Fn fn) {
  std::fflush(stdout);
  pid_t pid = fork();
  if (pid == 0) {
    alarm(5);
    if (!std::freopen("/dev/null", "w", stderr)) _exit(1);  // 想定どおりの assert の表示を抑える
    fn();
    _exit(0);
  }
  int st = 0;
  waitpid(pid, &st, 0);
  assert(WIFSIGNALED(st) && WTERMSIG(st) == SIGABRT);
}
static void unrepresentable() {
  const long long L = LLONG_MIN;
  expect_abort([&] { (void)F(L).inv(); });
  expect_abort([&] { (void)-F(L); });
  expect_abort([&] { (void)abs(F(L)); });
  expect_abort([&] { (void)F(1, L); });
  expect_abort([&] { (void)(F(1) / F(L)); });
  expect_abort([&] { (void)pow(F(1, 2), LLONG_MIN); });
  expect_abort([&] { (void)(F(LLONG_MAX) + F(1)); });
  using G = A::Fraction<i128>;
  const i128 big = static_cast<i128>(1) << 100;
  expect_abort([&] { (void)(G(big) * G(big)); });  // 途中の積が 128 bit を超える
  expect_abort([&] { (void)(G(1, big) + G(1, big + 1)); });  // 分母 big·(big+1) が 128 bit を超える
  expect_abort([&] { std::istringstream is("170141183460469231731687303715884105728"); G g; is >> g; });
}

int main() {
  fraction_extremes::run_all();
  unrepresentable();
  basics();
  overflow_boundaries();
  random_vs_ref();
  geometry_with_fraction();
  std::puts("fraction ok");
  return 0;
}
