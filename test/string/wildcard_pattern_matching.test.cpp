#define PROBLEM "https://judge.yosupo.jp/problem/wildcard_pattern_matching"
#include <iostream>
#include <string>

#include "../../cpp/include/string/string_index.hpp"

int main() {
  std::string s, t;
  std::cin >> s >> t;
  auto pos = amentorimaru::wildcard_match_fft(s, t, '*');
  std::string out(s.size() - t.size() + 1, '0');
  for (int p : pos) out[static_cast<std::size_t>(p)] = '1';
  std::cout << out << "\n";
}
