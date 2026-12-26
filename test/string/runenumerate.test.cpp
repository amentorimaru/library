#define PROBLEM "https://judge.yosupo.jp/problem/runenumerate"
#include <iostream>
#include <string>

#include "../../cpp/include/string/string_index.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::string s;
  std::cin >> s;
  auto r = amentorimaru::runs(s);
  std::string out = std::to_string(r.size()) + "\n";
  for (auto& [t, l, rr] : r) out += std::to_string(t) + " " + std::to_string(l) + " " + std::to_string(rr) + "\n";
  std::cout << out;
}
