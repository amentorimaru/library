#define PROBLEM "https://judge.yosupo.jp/problem/persistent_queue"
#include <cstdio>

#include "../../cpp/include/data_structure/sequence.hpp"

int main() {
  int q;
  if (std::scanf("%d", &q) != 1) return 1;
  amentorimaru::PersistentQueue<int> pq;
  while (q--) {
    int c, t;
    if (std::scanf("%d %d", &c, &t) != 2) return 1;
    if (c == 0) {
      int x;
      if (std::scanf("%d", &x) != 1) return 1;
      pq.push(t + 1, x);
    } else {
      std::printf("%d\n", pq.front(t + 1));
      pq.pop(t + 1);
    }
  }
}
