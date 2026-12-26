#define PROBLEM "https://judge.yosupo.jp/problem/range_kth_smallest"
#include <cstdio>
#include <vector>

#include "../../cpp/include/data_structure/wavelet.hpp"

int main() {
  int n, q;
  if (std::scanf("%d %d", &n, &q) != 2) return 1;
  std::vector<int> a(static_cast<std::size_t>(n));
  for (auto& x : a) if (std::scanf("%d", &x) != 1) return 1;
  amentorimaru::WaveletMatrix<int> wm(a);
  while (q--) {
    int l, r, k;
    if (std::scanf("%d %d %d", &l, &r, &k) != 3) return 1;
    std::printf("%d\n", wm.kth_smallest(l, r, k));
  }
}
