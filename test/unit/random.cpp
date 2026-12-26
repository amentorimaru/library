#undef NDEBUG
#include "../../cpp/include/random/random.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdio>
#include <numeric>
#include <set>
#include <vector>

namespace R = amentorimaru::random;
using i64 = long long;

int main() {
#ifdef LOCAL_TEST
  {  // 固定 seed なら乱数列は決定的
    unsigned long long x = 88172645463325252uLL;
    x ^= x << 7, x ^= x >> 9;
    assert(R::rng() == x);
  }
#endif
  // 閉区間・半開区間
  for (int i = 0; i < 100000; i++) {
    i64 a = R::rng(-3, 3);
    assert(-3 <= a && a <= 3);
    i64 b = R::randint(-3, 3);
    assert(-3 <= b && b < 3);
    assert(R::rng(5, 5) == 5 && R::randint(5, 6) == 5);
    R::rng(LLONG_MIN, LLONG_MAX);  // 全域（幅 2^64）
    i64 c = R::randint(LLONG_MIN, LLONG_MAX);
    assert(c < LLONG_MAX);
    i64 e = R::rng(LLONG_MAX - 1, LLONG_MAX);
    assert(e >= LLONG_MAX - 1);
    i64 f = R::randint(LLONG_MIN, LLONG_MIN + 2);
    assert(f == LLONG_MIN || f == LLONG_MIN + 1);
  }
  {  // 値がすべて出て、偏りが小さい
    std::vector<int> cnt(7);
    const int T = 700000;
    for (int i = 0; i < T; i++) cnt[R::rng(0, 6)]++;
    for (int c : cnt) assert(c > T / 7 * 0.97 && c < T / 7 * 1.03);
  }
  // randset
  assert(R::randset(3, 3, 0).empty());
  assert(R::randset(3, 8, 0).empty());
  assert((R::randset(3, 8, 5) == std::vector<i64>{3, 4, 5, 6, 7}));
  for (int iter = 0; iter < 20000; iter++) {
    i64 l = R::randint(-10, 10), w = R::randint(0, 15), n = R::rng(0, w);
    auto v = R::randset(l, l + w, n);
    assert((i64)v.size() == n);
    assert(std::is_sorted(v.begin(), v.end()));
    assert(std::adjacent_find(v.begin(), v.end()) == v.end());
    for (i64 x : v) assert(l <= x && x < l + w);
  }
  {  // r + 1 がオーバーフローする端
    auto v = R::randset(LLONG_MAX - 4, LLONG_MAX, 4);
    assert((v == std::vector<i64>{LLONG_MAX - 4, LLONG_MAX - 3, LLONG_MAX - 2, LLONG_MAX - 1}));
    auto u = R::randset(LLONG_MIN, LLONG_MAX, 1000);
    assert(u.size() == 1000 && std::adjacent_find(u.begin(), u.end()) == u.end());
  }
  {  // [3,8) から 3 個の全組合せが出る
    std::set<std::vector<i64>> seen;
    for (int i = 0; i < 20000; i++) seen.insert(R::randset(3, 8, 3));
    assert(seen.size() == 10);
  }
  // 実数
  double sum = 0;
  for (int i = 0; i < 1000000; i++) {
    double x = R::rnd();
    assert(0.0 <= x && x < 1.0);
    sum += x;
    double y = R::rnd(-2.5, 4.0);
    assert(-2.5 <= y && y < 4.0);
    double z = R::rnd(1.0, std::nextafter(1.0, 2.0));  // 幅 1 ulp でも r 未満
    assert(z == 1.0);
  }
  assert(sum > 499000 && sum < 501000);
  // シャッフル
  for (int n = 0; n < 50; n++) {
    std::vector<int> v(n);
    std::iota(v.begin(), v.end(), 0);
    R::randshf(v);
    std::vector<int> s = v;
    std::sort(s.begin(), s.end());
    for (int i = 0; i < n; i++) assert(s[i] == i);
  }
  {
    std::set<std::vector<int>> seen;
    for (int i = 0; i < 5000; i++) {
      std::vector<int> v = {0, 1, 2, 3};
      R::randshf(v);
      seen.insert(v);
    }
    assert(seen.size() == 24);
  }
  std::puts("random: ok");
}
