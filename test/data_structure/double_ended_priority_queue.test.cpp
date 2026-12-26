#define PROBLEM "https://judge.yosupo.jp/problem/double_ended_priority_queue"
#include <cstdio>

#include "../../cpp/include/data_structure/collections.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  amentorimaru::DoubleEndedPQ<int> pq;
  for (int i = 0; i < n; i++) {
    int x;
    if (std::scanf("%d", &x) != 1) return 1;
    pq.push(x);
  }
  while (q--) {
    int t;
    if (std::scanf("%d", &t) != 1) return 1;
    if (t == 0) {
      int x;
      if (std::scanf("%d", &x) != 1) return 1;
      pq.push(x);
    } else if (t == 1) {
      std::printf("%d\n", pq.min());
      pq.pop_min();
    } else {
      std::printf("%d\n", pq.max());
      pq.pop_max();
    }
  }
}
