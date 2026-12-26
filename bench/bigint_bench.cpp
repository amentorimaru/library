// BigInt の処理別測定（guide/fast.md）。-DAMENTORIMARU_BIGINT_KARATSUBA=N で切替点を変えて比較する
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <random>
#include <string>
#include <vector>

#include "../cpp/include/math/bigint.hpp"

using amentorimaru::BigInt;

static std::string digits(int n, std::mt19937& mt) {
  std::string s(1, char('1' + mt() % 9));
  while ((int)s.size() < n) s += char('0' + mt() % 10);
  return s;
}

template <typename F>
static double median_ms(F f, int rep) {
  std::vector<double> t;
  for (int r = 0; r < 8; r++) {
    auto s = std::chrono::steady_clock::now();
    for (int i = 0; i < rep; i++) f();
    auto e = std::chrono::steady_clock::now();
    if (r) t.push_back(std::chrono::duration<double, std::milli>(e - s).count() / rep);
  }
  std::sort(t.begin(), t.end());
  return t[3];
}

int main() {
  std::mt19937 mt(1);
  size_t sink = 0;
  std::printf("| 桁数 | 文字列→ | →文字列 | 加算 | 減算 | 同桁の積 | 18 桁との積 | 半分の桁で割る |\n|---|---|---|---|---|---|---|---|\n");
  for (int n : {18, 100, 1000, 10000, 100000}) {
    std::string sa = digits(n, mt), sb = digits(n, mt), ss = digits(18, mt), sh = digits(std::max(1, n / 2), mt);
    BigInt a(sa), b(sb), s(ss), h(sh);
    int rep = n <= 1000 ? 2000 : (n <= 10000 ? 20 : 1);
    double t0 = median_ms([&] { sink += BigInt(sa).is_zero(); }, rep);
    double t1 = median_ms([&] { sink += a.to_string().size(); }, rep);
    double t2 = median_ms([&] { sink += (a + b).sign(); }, rep);
    double t3 = median_ms([&] { sink += (a - b).sign(); }, rep);
    double t4 = median_ms([&] { sink += (a * b).sign(); }, n >= 100000 ? 1 : rep);
    double t5 = median_ms([&] { sink += (a * s).sign(); }, rep);
    double t6 = median_ms([&] { sink += (a / h).sign(); }, n >= 100000 ? 1 : rep);
    std::printf("| %d | %.4f | %.4f | %.4f | %.4f | %.4f | %.4f | %.4f |\n", n, t0, t1, t2, t3, t4, t5, t6);
  }
  std::fprintf(stderr, "sink %zu\n", sink);
}
