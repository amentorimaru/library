// RNG-08〜11、TIME-02〜06、BASE-03〜09、IO-04・09、ARR-04・06・07・12〜15 の検査
#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <functional>
#include <numeric>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include "../../cpp/include/array/array.hpp"
#include "../../cpp/include/base/base.hpp"
#include "../../cpp/include/base/debug.hpp"
#include "../../cpp/include/io/io.hpp"
#include "../../cpp/include/other/timer.hpp"
#include "../../cpp/include/random/random.hpp"

namespace A = amentorimaru;
namespace R = amentorimaru::random;
using ll = long long;
static size_t z(int x) { return static_cast<size_t>(x); }

int main() {
  // RNG-08
  for (int n = 0; n < 10; n++) {
    auto p = R::random_permutation(n);
    std::vector<int> s = p;
    std::sort(s.begin(), s.end());
    for (int i = 0; i < n; i++) assert(s[z(i)] == i);
  }
  {  // RNG-09：頻度が重みに比例、重み 0 は出ない
    R::WeightedSampler ws(std::vector<int>{0, 1, 0, 3, 0});
    std::vector<int> cnt(5);
    const int T = 400000;
    for (int i = 0; i < T; i++) cnt[z(ws())]++;
    assert(cnt[0] == 0 && cnt[2] == 0 && cnt[4] == 0);
    assert(std::abs(cnt[3] / double(T) - 0.75) < 0.005);
    R::WeightedSampler one(std::vector<double>{0.0, 2.5});
    for (int i = 0; i < 1000; i++) assert(one() == 1);
  }
  {  // RNG-10：平均と分散
    double s = 0, s2 = 0;
    const int T = 400000;
    for (int i = 0; i < T; i++) {
      double x = R::normal(3.0, 2.0);
      assert(std::isfinite(x));
      s += x, s2 += x * x;
    }
    double m = s / T, var = s2 / T - m * m;
    assert(std::abs(m - 3.0) < 0.02 && std::abs(var - 4.0) < 0.05);
    assert(R::normal(5.0, 0.0) == 5.0);
  }
  {  // RNG-11
    auto st = R::get_state();
    std::vector<unsigned long long> a, b;
    for (int i = 0; i < 10; i++) a.push_back(R::rng());
    R::set_state(st);
    for (int i = 0; i < 10; i++) b.push_back(R::rng());
    assert(a == b);
  }
  {  // TIME-02〜06（guide の例：予算 2000 で 500 経過なら残り 1500、進捗 0.25）
    A::other::Timer t;
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    assert(t.remaining(10) == 0 && t.remaining(100000) <= 100000 - 20);
    assert(t.progress(10) == 1.0 && t.progress(1000000) > 0 && t.elapsed_sec() >= 0.02);
    auto d = A::other::deadlines(2000, {1, 2, 1});
    assert((d == std::vector<ll>{500, 1500, 2000}));
    A::other::ThrottledClock c(4);
    long long v0 = c();
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
    assert(c() == v0 && c() == v0 && c() == v0 && c() >= v0 + 5);
    A::other::StopCondition s1(1000000, 3);
    assert(!s1(2) && s1(3));
    A::other::StopCondition s2(0);
    assert(s2(0));
    A::other::Profiler<4> pr;
    pr.start(2), pr.stop(2), pr.start(2), pr.stop(2);
    std::ostringstream os;
    pr.report(os);
    assert(pr.count[2] == 2 && os.str().find("[2]") == 0);
  }
  {  // BASE-03
    auto v = A::make_vec<int>(2, 3, -1);
    assert(v.size() == 2 && v[1].size() == 3 && v[1][2] == -1);
    auto w = A::make_vec<ll>(2, 0, 4, 7LL);
    assert(w[1].empty());
    auto x = A::make_vec<double>(3, 1.5);
    assert(x[2] == 1.5);
  }
  {  // BASE-05
    auto fib = A::rec_lambda([](auto&& self, int n) -> ll { return n < 2 ? n : self(n - 1) + self(n - 2); });
    assert(fib(20) == 6765);
    std::vector<std::vector<int>> ch = {{1, 2}, {}, {3}, {}};
    int cnt = 0;
    A::rec_lambda([&](auto&& dfs, int v) -> void {
      cnt++;
      for (int c : ch[z(v)]) dfs(c);
    })(0);
    assert(cnt == 4);
  }
  {  // BASE-06 / BASE-07
    std::vector<int> e;
    assert(A::isize(e) - 1 == -1);
    std::vector<int> v = {5, 6, 7};
    for (auto [i, x] : A::enumerate(v)) x += static_cast<int>(i);
    assert((v == std::vector<int>{5, 7, 9}));
    std::string s;
    for (auto [i, ch] : A::enumerate(std::string("ab"))) s += std::to_string(i) + ch;
    assert(s == "0a1b");
  }
  {  // BASE-08
    A::StaticVector<int, 3> sv;
    assert(sv.empty());
    sv.push_back(1), sv.push_back(2), sv.push_back(3);
    assert(sv.size() == 3 && sv[2] == 3 && sv.back() == 3);
    sv.pop_back();
    int sum = 0;
    for (int x : sv) sum += x;
    assert(sum == 3);
  }
  {  // BASE-09
    A::FlatIndex<3> f({2, 3, 4});
    assert(f.size() == 24 && f(1, 2, 3) == 23 && f(0, 1, 0) == 4);
    for (size_t id = 0; id < 24; id++) {
      auto c = f.unflatten(id);
      assert(f(c[0], c[1], c[2]) == id);
    }
  }
  {  // BASE-04
    std::ostringstream os;
    A::debug_print(os, std::vector<std::pair<int, std::string>>{{1, "a"}, {2, "b"}});
    assert(os.str() == "{(1, \"a\"), (2, \"b\")}");
    std::ostringstream o2;
    A::debug_range(std::vector<int>{4, 5, 6, 7}, 1, 10, o2);
    assert(o2.str() == "[1, 4): 1:5 2:6 3:7\n");
    std::ostringstream o3;
    A::detail::debug_names(o3, "x, f(a, b)", 3, std::make_tuple(1, 2));
    assert(o3.str() == "x = 3, f(a, b) = (1, 2)\n");
    AM_DEBUG(o3.str());  // LOCAL 未定義なので何もしない
  }
  {  // IO-04 / IO-09
    std::istringstream is("1 x 2 3.5 4");
    auto p = A::read<std::pair<int, char>>(is);
    auto t = A::read<std::tuple<ll, double, int>>(is);
    assert(p.first == 1 && p.second == 'x' && std::get<1>(t) == 3.5 && std::get<2>(t) == 4);
    std::ostringstream os;
    A::detail::write_one(os, std::make_tuple(1, std::string("b"), std::make_pair(2, 3)));
    assert(os.str() == "1 b 2 3");
    assert(A::fixed(3.14159, 3) == "3.142" && A::fixed(-0.5, 0) == "-0" && A::fixed(2, 2) == "2.00");
    assert(A::fixed(1e20, 1) == "100000000000000000000.0");
  }
  // ARR
  std::mt19937 mt(5);
  for (int it = 0; it < 1000; it++) {
    int n = int(mt() % 9);
    std::vector<int> p(z(n)), q(z(n)), a(z(n));
    std::iota(p.begin(), p.end(), 0), std::iota(q.begin(), q.end(), 0);
    std::shuffle(p.begin(), p.end(), mt), std::shuffle(q.begin(), q.end(), mt);
    for (auto& x : a) x = int(mt() % 5);
    // ARR-04
    auto b = A::permute(a, p);
    for (int i = 0; i < n; i++) assert(b[z(i)] == a[z(p[z(i)])]);
    // ARR-06
    auto r = A::compose(p, q);
    for (int i = 0; i < n; i++) assert(r[z(i)] == p[z(q[z(i)])]);
    long long k = mt() % 30;
    std::vector<int> pw(z(n));
    std::iota(pw.begin(), pw.end(), 0);
    for (long long j = 0; j < k; j++) pw = A::compose(p, pw);
    assert(A::permutation_power(p, k) == pw);
    assert(A::permutation_power(p, 1000000000000000000LL) == A::permutation_power(p, 1000000000000000000LL % 840 + 840));
    // ARR-07
    auto cs = A::cycles(p);
    std::vector<int> seen(z(n), 0);
    for (auto& c : cs) {
      assert(c[0] == *std::min_element(c.begin(), c.end()));
      for (size_t i = 0; i < c.size(); i++) seen[z(c[i])]++, assert(p[z(c[i])] == c[(i + 1) % c.size()]);
    }
    for (int x : seen) assert(x == 1);
    // ARR-12
    auto d = A::adjacent_diff(a);
    assert(d.size() == (n ? z(n - 1) : 0));
    for (size_t i = 0; i < d.size(); i++) assert(d[i] == a[i + 1] - a[i]);
    // ARR-13
    std::vector<std::pair<int, int>> iv;
    for (int j = 0; j < n; j++) {
      int l = int(mt() % 12), w = int(mt() % 4) - 1;
      iv.emplace_back(l, l + w);
    }
    auto mg = A::merge_intervals(iv);
    std::vector<char> cov(20, 0), cov2(20, 0);
    for (auto [l, rr] : iv)
      for (int x = l; x < rr; x++) cov[z(x)] = 1;
    for (size_t i = 0; i < mg.size(); i++) {
      assert(mg[i].first < mg[i].second);
      if (i) assert(mg[i - 1].second < mg[i].first);
      for (int x = mg[i].first; x < mg[i].second; x++) cov2[z(x)] = 1;
    }
    assert(cov == cov2);
    // ARR-14（非可換：文字列連結）
    std::vector<std::string> sv;
    for (int x : a) sv.push_back(std::string(1, char('a' + x)));
    auto ex = A::exclusive_products(sv, std::plus<std::string>(), std::string());
    for (int i = 0; i < n; i++) {
      std::string e;
      for (int j = 0; j < n; j++)
        if (j != i) e += sv[z(j)];
      assert(ex[z(i)] == e);
    }
    // ARR-15
    auto rk = A::stable_rank(a);
    for (int i = 0; i < n; i++)
      for (int j = 0; j < n; j++)
        if (i != j) assert((rk[z(i)] < rk[z(j)]) == (a[z(i)] < a[z(j)] || (a[z(i)] == a[z(j)] && i < j)));
  }
  std::puts("extras: ok");
}
