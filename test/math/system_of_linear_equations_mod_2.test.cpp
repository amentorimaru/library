#define PROBLEM "https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2"
#include <cstdio>
#include <string>
#include <algorithm>
#include <vector>

#include "../../cpp/include/math/gf2.hpp"

int main() {
  int n, m;
  if (std::scanf("%d %d", &n, &m) != 2) return 1;
  amentorimaru::BitMatrix a(static_cast<std::size_t>(n), static_cast<std::size_t>(m));
  std::vector<char> buf(static_cast<std::size_t>(std::max(n, m)) + 2);
  for (int i = 0; i < n; i++) {
    if (std::scanf("%s", buf.data()) != 1) return 1;
    for (int j = 0; j < m; j++) a.set(static_cast<std::size_t>(i), static_cast<std::size_t>(j), buf[static_cast<std::size_t>(j)] == '1');
  }
  if (std::scanf("%s", buf.data()) != 1) return 1;
  std::vector<int> b(static_cast<std::size_t>(n));
  for (int i = 0; i < n; i++) b[static_cast<std::size_t>(i)] = buf[static_cast<std::size_t>(i)] == '1';
  auto s = a.solve(b);
  if (!s) {
    std::puts("-1");
    return 0;
  }
  auto out = [](const std::vector<int>& v) {
    std::string t;
    for (int x : v) t += static_cast<char>('0' + x);
    std::puts(t.c_str());
  };
  std::printf("%zu\n", s->second.size());
  out(s->first);
  for (auto& v : s->second) out(v);
}
