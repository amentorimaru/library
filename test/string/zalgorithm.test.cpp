#define PROBLEM "https://judge.yosupo.jp/problem/zalgorithm"
#include <iostream>
#include <string>

#include "../../cpp/include/string/string_algo.hpp"

int main() {
  std::string s;
  std::cin >> s;
  auto z = amentorimaru::z_algorithm(s);
  for (std::size_t i = 0; i < z.size(); i++) std::cout << z[i] << (i + 1 == z.size() ? '\n' : ' ');
}
