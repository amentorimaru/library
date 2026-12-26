#define PROBLEM "https://judge.yosupo.jp/problem/number_of_substrings"
#include <iostream>
#include <string>

#include "../../cpp/include/string/suffix_array.hpp"

int main() {
  std::string s;
  std::cin >> s;
  auto sa = amentorimaru::suffix_array(s);
  auto lcp = amentorimaru::lcp_array(s, sa);
  long long n = static_cast<long long>(s.size()), res = n * (n + 1) / 2;
  for (int x : lcp) res -= x;
  std::cout << res << '\n';
}
