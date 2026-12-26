#define PROBLEM "https://judge.yosupo.jp/problem/lyndon_factorization"
#include <iostream>
#include <string>

#include "../../cpp/include/string/string_index.hpp"

int main() {
  std::string s;
  std::cin >> s;
  auto a = amentorimaru::lyndon_factorization(s);
  std::string out;
  for (std::size_t i = 0; i < a.size(); i++) out += std::to_string(a[i]) + (i + 1 == a.size() ? "\n" : " ");
  std::cout << out;
}
