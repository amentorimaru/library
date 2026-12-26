#define PROBLEM "https://judge.yosupo.jp/problem/set_xor_min"
#include <cstdio>

#include "../../cpp/include/data_structure/sequence.hpp"

int main() {
  int q;
  if (std::scanf("%d", &q) != 1) return 1;
  amentorimaru::BinaryTrie<30> t;
  while (q--) {
    int c;
    unsigned long long x;
    if (std::scanf("%d %llu", &c, &x) != 2) return 1;
    if (c == 0) {
      if (!t.count(x)) t.insert(x);
    } else if (c == 1) {
      if (t.count(x)) t.erase(x);
    } else {
      std::printf("%llu\n", static_cast<unsigned long long>(t.min_xor(x)));
    }
  }
}
