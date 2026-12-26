#undef NDEBUG
#include "../../cpp/include/graph/dsu.hpp"

#include <algorithm>
#include <cassert>
#include <cstdio>
#include <map>
#include <random>
#include <vector>

using amentorimaru::DSU;

// 愚直なラベル管理と分割・サイズ・成分数を比較する
static void check(DSU& d, const std::vector<int>& label) {
  int n = (int)label.size();
  std::map<int, std::vector<int>> expect;
  for (int v = 0; v < n; v++) expect[label[v]].push_back(v);
  assert(d.count() == (int)expect.size());
  for (int a = 0; a < n; a++) {
    assert(d.size(a) == (int)expect[label[a]].size());
    assert(d.same(a, d.leader(a)));
    for (int b = 0; b < n; b++) assert(d.same(a, b) == (label[a] == label[b]));
  }
  auto g = d.groups();
  std::vector<std::vector<int>> e;
  for (auto& [_, vs] : expect) e.push_back(vs);
  for (auto& vs : g) {
    assert(!vs.empty());
    assert(std::is_sorted(vs.begin(), vs.end()));
  }
  std::sort(g.begin(), g.end());
  std::sort(e.begin(), e.end());
  assert(g == e);
}

int main() {
  {  // n = 0
    DSU d;
    assert(d.count() == 0);
    assert(d.groups().empty());
    DSU d0(0);
    assert(d0.count() == 0);
  }
  {  // 単点・自己併合
    DSU d(1);
    assert(d.count() == 1 && d.size(0) == 1 && d.leader(0) == 0);
    assert(d.merge(0, 0) == 0);
    assert(d.count() == 1 && d.size(0) == 1);
    assert(d.groups() == std::vector<std::vector<int>>{{0}});
  }
  {  // 重複・逆順併合
    DSU d(4);
    int r = d.merge(1, 2);
    assert(r == d.leader(1) && r == d.leader(2));
    assert(d.count() == 3);
    assert(d.merge(2, 1) == r && d.merge(1, 2) == r);
    assert(d.count() == 3 && d.size(1) == 2);
    std::vector<int> label = {0, 1, 1, 3};
    check(d, label);
  }
  {  // 全連結（鎖状・逆順）
    const int n = 1000;
    DSU d(n);
    for (int i = n - 1; i > 0; i--) d.merge(i, i - 1);
    assert(d.count() == 1 && d.size(0) == n && d.size(n - 1) == n);
    auto g = d.groups();
    assert(g.size() == 1 && (int)g[0].size() == n && std::is_sorted(g[0].begin(), g[0].end()));
  }
  // 小規模乱択
  std::mt19937 mt(12345);
  for (int iter = 0; iter < 3000; iter++) {
    int n = int(mt() % 12) + 1;
    DSU d(n);
    std::vector<int> label(n);
    for (int i = 0; i < n; i++) label[i] = i;
    check(d, label);
    int ops = int(mt() % 20);
    for (int k = 0; k < ops; k++) {
      int a = int(mt() % unsigned(n)), b = int(mt() % unsigned(n));
      int la = label[a], lb = label[b];
      int r = d.merge(a, b);
      assert(r == d.leader(a) && r == d.leader(b));
      if (la != lb)
        for (auto& x : label)
          if (x == lb) x = la;
      check(d, label);
    }
  }
  std::puts("dsu: ok");
}
