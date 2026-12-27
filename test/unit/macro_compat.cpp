// 普段のテンプレートの all マクロを定義した後に include しても、ライブラリと利用者の all(v) が両方動くこと
#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <vector>
using namespace std;
#define all(i) begin(i), end(i)

#include "../../cpp/include/data_structure/collections.hpp"
#include "../../cpp/include/math/fps.hpp"
#include "../../cpp/include/tree/static_top_tree.hpp"

namespace A = amentorimaru;

int main() {
  vector<int> v{3, 1, 2};
  sort(all(v));
  assert((v == vector<int>{1, 2, 3}));

  {  // SWAGDeque の pop で sequence() を通る
    auto add = [](long long x, long long y) { return x + y; };
    A::SWAGDeque<long long, decltype(add)> d(add, 0);
    for (long long i = 1; i <= 10; i++) d.push_back(i);
    d.pop_front();
    d.pop_front();
    assert(d.fold() == 52);
    vector<long long> s = d.sequence();
    assert(s.size() == 8 && s.front() == 3);
  }
  {  // AVX2 が使える環境では内部の AVX2 経路も通る長さで畳み込む
    using mint = A::modint998244353;
    vector<mint> a(300), b(200);
    for (size_t i = 0; i < a.size(); i++) a[i] = static_cast<unsigned>(i + 1);
    for (size_t i = 0; i < b.size(); i++) b[i] = static_cast<unsigned>(2 * i + 1);
    auto c = A::convolution(a, b);
    for (size_t k : {size_t{0}, size_t{150}, size_t{498}}) {
      mint e = 0;
      for (size_t i = 0; i < a.size(); i++)
        if (k >= i && k - i < b.size()) e += a[i] * b[k - i];
      assert(c[k] == e);
    }
  }
  {  // 木全体の頂点数を StaticTopTree で集約する
    A::Graph<long long> g(6);
    int es[5][2] = {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}};
    for (auto& e : es) g.add_undirected_edge(e[0], e[1], 1);
    struct Path {
      long long cnt, sum;  // 頂点数と、使わない値
    };
    auto stt = A::make_static_top_tree<Path, long long>(
        g, 0, [](int) { return Path{1, 1}; }, [](long long pt, int) { return Path{1 + pt, 1 + pt}; },
        [](Path top, Path bot) { return Path{top.cnt + bot.cnt, top.sum + bot.sum}; },
        [](long long x, long long y) { return x + y; }, [](Path p) { return p.cnt; });
    assert(stt.whole().cnt == 6);
    assert((stt.all)().cnt == 6);
    vector<int> w{5, 4};
    sort(all(w));
    assert(w[0] == 4);
  }
}
