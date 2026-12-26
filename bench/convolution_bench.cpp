// convolution_mod（法 998244353）の測定（NEXT.md 第2回 7）。入出力は vector<long long>、型変換込み。
// 入力は mt19937 seed 47、各要素は mt() % 2000000000 - 1000000000。ウォームアップ 1 回の後に 9 回測り中央値。
// 出力全体のハッシュを表示し、変更前後で一致することを確認する。
// g++ -std=c++20 -O2 bench/convolution_bench.cpp && ./a.out
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <random>
#include <vector>

#include "../cpp/include/math/convolution.hpp"

namespace A = amentorimaru;

int main() {
  for (int n : {1024, 65536}) {
    std::mt19937 mt(47);
    std::vector<long long> a(static_cast<std::size_t>(n)), b(static_cast<std::size_t>(n));
    for (auto& x : a) x = static_cast<long long>(mt() % 2000000000u) - 1000000000;
    for (auto& x : b) x = static_cast<long long>(mt() % 2000000000u) - 1000000000;
    std::uint64_t h = 0;
    std::vector<double> t;
    const int rep = n <= 1024 ? 50 : 1;
    for (int r = 0; r < 10; r++) {
      auto s = std::chrono::steady_clock::now();
      std::vector<long long> c;
      for (int i = 0; i < rep; i++) c = A::convolution_mod(a, b);
      auto e = std::chrono::steady_clock::now();
      if (r == 0) {
        for (long long x : c) h = h * 1000003 + static_cast<std::uint64_t>(x);
        continue;  // ウォームアップ
      }
      t.push_back(std::chrono::duration<double, std::milli>(e - s).count() / rep);
    }
    std::sort(t.begin(), t.end());
    std::printf("n=%d  median %.3f ms  (min %.3f, max %.3f, runs %zu)  hash %016llx\n", n, t[t.size() / 2], t.front(), t.back(), t.size(),
                static_cast<unsigned long long>(h));
  }
}
