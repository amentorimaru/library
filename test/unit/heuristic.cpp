#undef NDEBUG
#include <cassert>
#include <cstdio>
#include <thread>
#include <vector>

#include "../../cpp/include/heuristic/annealing.hpp"
#include "../../cpp/include/heuristic/beamsearch.hpp"
#include "../../cpp/include/other/timer.hpp"

namespace A = amentorimaru;

// 0 と 1 を往復するだけの状態。同じ状態を再訪しないと進めない。
struct Toggle {
  int x, depth;
  long long hash() const { return x; }
  std::vector<Toggle> search() const { return {Toggle{1 - x, depth + 1}}; }
  friend bool operator<(const Toggle& a, const Toggle& b) { return a.depth < b.depth; }
};

// 子に同じ状態が多数現れる例。score は値そのもの
struct Walk {
  int x, depth;
  long long hash() const { return x; }
  std::vector<Walk> search() const {
    if (depth == 5) return {};
    return {Walk{x + 1, depth + 1}, Walk{x - 1, depth + 1}, Walk{x + 1, depth + 1}};
  }
  friend bool operator<(const Walk& a, const Walk& b) { return a.x < b.x || (a.x == b.x && a.depth < b.depth); }
};

int main() {
  {  // Timer
    A::other::Timer t;
    long long a = t();
    std::this_thread::sleep_for(std::chrono::milliseconds(30));
    long long b = t.elapsed();
    assert(0 <= a && a <= b && b >= 30);
    t.reset();
    assert(t() < 30);
  }
  {  // 焼きなまし：-(x-37)^2 の最大化
    auto f = [](const int& x) { return x + (A::random::randint(0, 2) ? 1 : -1); };
    auto sc = [](const int& x) { return -(long long)(x - 37) * (x - 37); };
    A::other::Timer t;
    int r = A::BasicAnnealing(f, 50, 10.0, 0.01, sc, 0);
    assert(r == 37);
    assert(t() >= 50);
    // 始終温度が等しい場合も可
    int r2 = A::BasicAnnealing(f, 10, 1.0, 1.0, sc, 37);
    assert(r2 == 37);
  }
  {  // 基本ビームサーチ
    A::BeamSearch<Walk> bs;
    bs.beam_size = 2;
    bs.que.push(Walk{0, 0});
    int gen = 0;
    while (bs.run()) gen++;
    assert(gen == 5 && bs.que.size() == 2);
    std::vector<int> xs;
    while (!bs.que.empty()) xs.push_back(bs.que.top().x), bs.que.pop();
    assert((xs == std::vector<int>{5, 5}));  // 重複を許すので同じ状態が 2 個
  }
  {  // 世代内重複排除
    A::HashedBeamSearch<Walk> hs;
    hs.beam_size = 2;
    hs.beam_set.insert(Walk{0, 0});
    int gen = 0;
    while (hs.run()) gen++;
    assert(gen == 5 && hs.beam_set.size() == 2);
    assert(hs.beam_set.rbegin()->x == 5 && hs.beam_set.begin()->x == 3);
  }
  {  // 再訪が必要な例：旧実装は 3 世代目で止まった
    A::HashedBeamSearch<Toggle> hs;
    hs.beam_size = 1;
    hs.beam_set.insert(Toggle{0, 0});
    for (int i = 0; i < 10; i++) assert(hs.run());
    assert(hs.beam_set.size() == 1 && hs.beam_set.begin()->depth == 10 && hs.beam_set.begin()->x == 0);
  }
  std::puts("heuristic: ok");
}
