#define PROBLEM "https://judge.yosupo.jp/problem/predecessor_problem"
#include <cstdio>
#include <vector>

#include "../../cpp/include/data_structure/collections.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<char> s(static_cast<std::size_t>(n) + 1);
  if (std::scanf("%s", s.data()) != 1) return 1;
  amentorimaru::IntegerSet st(n);
  for (int i = 0; i < n; i++) if (s[static_cast<std::size_t>(i)] == '1') st.insert(i);
  while (q--) {
    int c, k;
    if (std::scanf("%d %d", &c, &k) != 2) return 1;
    if (c == 0) st.insert(k);
    else if (c == 1) st.erase(k);
    else if (c == 2) std::printf("%d\n", st.contains(k) ? 1 : 0);
    else if (c == 3) std::printf("%d\n", st.next(k));
    else std::printf("%d\n", st.prev(k));
  }
}
