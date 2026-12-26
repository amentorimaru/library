#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_palindromes"
#include <iostream>
#include <string>

#include "../../cpp/include/string/string_algo.hpp"

int main() {
  std::string s;
  std::cin >> s;
  auto [odd, even] = amentorimaru::manacher(s);
  // 中心 0, 0.5, 1, … ごとの最長回文の長さ
  const std::size_t n = s.size();
  for (std::size_t i = 0; i < 2 * n - 1; i++) {
    int len = i % 2 == 0 ? 2 * odd[i / 2] - 1 : 2 * even[i / 2 + 1];
    std::cout << len << (i + 2 == 2 * n ? '\n' : ' ');
  }
}
