#define PROBLEM "https://judge.yosupo.jp/problem/suffixarray"
#include <iostream>
#include <string>

#include "../../cpp/include/string/suffix_array.hpp"

int main() {
  std::string s;
  std::cin >> s;
  auto sa = amentorimaru::suffix_array(s);
  for (std::size_t i = 0; i < sa.size(); i++) std::cout << sa[i] << (i + 1 == sa.size() ? '\n' : ' ');
}
