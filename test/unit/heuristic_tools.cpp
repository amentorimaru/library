#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <map>
#include <numeric>
#include <set>
#include <vector>

#include "../../cpp/include/heuristic/ahc.hpp"
#include "../../cpp/include/heuristic/beam_tools.hpp"
#include "../../cpp/include/heuristic/local_search.hpp"
#include "../../cpp/include/other/timer.hpp"

namespace A = amentorimaru;

// 列 a に対し a[i] == target[i] の個数が得点
struct Seq {
  std::vector<int> a;
};
static const std::vector<int> kTarget{3, 1, 4, 1, 5, 9, 2, 6};
static int match(const Seq& s) {
  int c = 0;
  for (std::size_t i = 0; i < s.a.size(); i++) c += s.a[i] == kTarget[i];
  return c;
}
static Seq mutate_one(const Seq& s) {
  Seq t = s;
  t.a[A::random_index(t.a.size())] = static_cast<int>(A::random_index(10));
  return t;
}

// 差分ビームサーチ用。長さ D の 0/1 列を作り、得点 = Σ (i 番目の値 × w[i]) − 連続する 1 の罰
struct BitState {
  std::vector<int> w;
  std::vector<int> cur;
  long long score = 0;
  int applies = 0;
  void apply(int b) {
    applies++;
    score += b * w[cur.size()] - (b && !cur.empty() && cur.back() ? 5 : 0);
    cur.push_back(b);
  }
  void rollback(int b) {
    cur.pop_back();
    score -= b * w[cur.size()] - (b && !cur.empty() && cur.back() ? 5 : 0);
  }
  template <typename F>
  void expand(F&& push) {
    if (cur.size() == w.size()) return;
    for (int b = 0; b < 2; b++) {
      apply(b);
      // 以後の得点は長さと末尾だけで決まるので、それを状態キーにしても最適は失われない
      push(b, score, cur.size() * 2 + static_cast<std::uint64_t>(b));
      rollback(b);
    }
  }
};

static long long eval_bits(const std::vector<int>& w, const std::vector<int>& bits) {
  long long s = 0;
  for (std::size_t i = 0; i < bits.size(); i++) s += bits[i] * w[i] - (bits[i] && i > 0 && bits[i - 1] ? 5 : 0);
  return s;
}

// 三目並べ風の 1 人ゲーム: 1..9 を順に選ぶ。合計 15 にちょうどなれば報酬 1
struct Pick {
  int sum = 0, steps = 0;
  std::vector<int> legal_moves() const {
    std::vector<int> r;
    for (int x = 1; x <= 9; x++) if (sum + x <= 15) r.push_back(x);
    return r;
  }
  void apply(const int& x) { sum += x, steps++; }
  bool is_terminal() const { return sum == 15 || steps == 2 || legal_moves().empty(); }
};

// Chokudai Search 用。深さごとに +1 / +2 / -1 を選ぶ
struct Path {
  int value, depth;
  std::vector<Path> search() const { return {{value + 1, depth + 1}, {value + 2, depth + 1}, {value - 1, depth + 1}}; }
  friend bool operator<(const Path& a, const Path& b) { return a.value < b.value; }
};

int main() {
  A::random::set_state(12345);
  {  // SA-01 / SA-02 / SA-11
    Seq init{std::vector<int>(8, 0)};
    auto res = A::hill_climbing(init, mutate_one, match, [](long long it) { return it >= 20000; });
    assert(match(res) == 8);
    int calls = 0;
    auto best = A::multi_start(
        5, [&](int t) { calls++; return Seq{std::vector<int>(8, t)}; }, [](Seq s) { return s; }, match);
    assert(calls == 5 && best.a[0] == 1);  // t=1 は 2 個一致（他は高々 1 個）
    auto lns = A::large_neighborhood_search(
        init,
        [](Seq s) {
          for (int k = 0; k < 3; k++) s.a[A::random_index(8)] = -1;
          return s;
        },
        [](Seq s) {
          for (auto& x : s.a) if (x < 0) x = static_cast<int>(A::random_index(10));
          return s;
        },
        match, [](long long it) { return it >= 20000; });
    assert(match(lns) == 8);
  }
  {  // SA-04 / SA-05
    assert(A::linear_temperature(10, 2, 0) == 10 && A::linear_temperature(10, 2, 1) == 2);
    assert(std::abs(A::linear_temperature(10, 2, 0.5) - 6) < 1e-12);
    assert(std::abs(A::exponential_temperature(100, 1, 0.5) - 10) < 1e-9);
    assert(std::abs(A::exponential_temperature(100, 1, 1) - 1) < 1e-12);
    double t = A::estimate_temperature({-3, 3, -6, 6}, std::exp(-1.0));
    assert(std::abs(t - 4.5) < 1e-9);
    // 例: 悪化 3、温度 3 で受理率 exp(-1)
    assert(std::abs(std::exp(-3.0 / 3.0) - 0.36787944117) < 1e-9);
  }
  {  // SA-06
    A::WeightedChoice c(std::vector<int>{1, 0, 3});
    std::vector<int> cnt(3);
    for (int i = 0; i < 40000; i++) cnt[static_cast<std::size_t>(c())]++;
    assert(cnt[1] == 0 && std::abs(cnt[2] / 40000.0 - 0.75) < 0.02);
    c.set(0, 0);
    for (int i = 0; i < 100; i++) assert(c() == 2);
  }
  {  // SA-07 / SA-08 / SA-09: 0/1 列の 1 の個数を最大化（差分は ±1）
    std::vector<int> x(30, 0);
    std::size_t last = 0;
    A::BestKeeper<std::vector<int>, double> keep;
    keep.update(x, 0);
    A::AcceptanceStats st;
    A::DiffAnnealer an;
    an.max_iter = 20000;
    auto res = an.run(
        0,
        [&] {
          last = A::random_index(x.size());
          x[last] ^= 1;
          return x[last] ? 1 : -1;
        },
        [&] { x[last] ^= 1; }, [](double p) { return A::exponential_temperature(2, 0.01, p); },
        [&](double s) { keep.update(x, s); });
    st.add(true), st.add(false), st.add(true);
    assert(st.trials == 3 && st.accepted == 2 && std::abs(st.rate() - 2.0 / 3) < 1e-12);
    st.reset();
    assert(st.rate() == 0);
    assert(res.iterations == 20000 && res.accepted > 0);
    assert(res.score == std::accumulate(x.begin(), x.end(), 0));
    assert(res.best_score == 30 && keep.best_score == 30);
    assert(std::accumulate(keep.best.begin(), keep.best.end(), 0) == 30);
    assert(!keep.update(x, 30));  // 同点では更新しない
    A::BestKeeper<int> empty;
    assert(!empty.has());
    A::DiffAnnealer timed;
    timed.time_limit = 20;
    A::other::Timer tm;
    timed.run(0, [] { return -1; }, [] {}, [](double) { return 1.0; });
    assert(tm() >= 20 && tm() < 200);
  }
  {  // SA-10
    A::TabuList tabu(4, 3);
    assert(tabu.allowed(2, 0));
    tabu.add(2, 5);
    assert(!tabu.allowed(2, 5) && !tabu.allowed(2, 7) && tabu.allowed(2, 8) && tabu.allowed(1, 6));
  }
  {  // AHC-01
    A::Zobrist z(5, 3);
    std::vector<int> a{0, 1, 2, 1, 0};
    auto h = z.hash(a);
    auto h2 = z.update(h, 2, 2, 0);
    a[2] = 0;
    assert(h2 == z.hash(a) && h2 != h);
    assert(z.update(h2, 2, 0, 2) == h);
  }
  {  // AHC-02
    A::VersionedArray<int> v(4, -1);
    v.set(1, 5);
    assert(v.get(1) == 5 && v.get(0) == -1);
    v.clear();
    assert(v.get(1) == -1);
    v.now = 0xFFFFFFFFu;  // 一周の直前
    v.set(2, 7);
    v.clear();
    assert(v.now == 1 && v.get(2) == -1 && v.get(1) == -1);
  }
  {  // AHC-03
    A::IndexSet s(10);
    std::set<int> ref;
    for (int it = 0; it < 2000; it++) {
      int x = static_cast<int>(A::random_index(10));
      if (A::random_index(2)) assert(s.insert(x) == ref.insert(x).second);
      else assert(s.erase(x) == (ref.erase(x) == 1));
      assert(static_cast<std::size_t>(s.size()) == ref.size());
      for (int y = 0; y < 10; y++) assert(s.contains(y) == (ref.count(y) == 1));
      if (!s.empty()) assert(ref.count(s.random()));
    }
    s.clear();
    assert(s.empty() && !s.contains(3));
  }
  {  // AHC-04
    A::TopK<int> t(3);
    for (int x : {5, 1, 9, 7, 3, 9}) t.push(x);
    assert(t.size() == 3 && t.min() == 7);
    assert((t.sorted() == std::vector<int>{9, 9, 7}));
    A::TopK<int, std::greater<int>> small(2);  // 小さい方から 2 個
    for (int x : {5, 1, 9, 2}) small.push(x);
    assert((small.sorted() == std::vector<int>{1, 2}));
  }
  {  // AHC-05
    A::MemoryPool<int> p(2);
    int a = p.alloc(), b = p.alloc();
    assert(a != b && a >= 0 && b >= 0 && p.alloc() == -1);
    p[a] = 3;
    p.release(a);
    assert(p.available() == 1 && p.alloc() == a);
  }
  {  // AHC-06
    A::BitPack bp({3, 5, 1});
    auto code = bp.pack(std::vector<int>{5, 17, 1});
    assert((bp.unpack(code) == std::vector<std::uint64_t>{5, 17, 1}));
    code = bp.set(code, 1, 2);
    assert(bp.get(code, 0) == 5 && bp.get(code, 1) == 2 && bp.get(code, 2) == 1);
    A::BitPack full({64});
    assert(full.get(full.pack(std::vector<std::uint64_t>{~0ULL}), 0) == ~0ULL);
  }
  {  // AHC-07 / AHC-11
    int r = A::rollout(0, [](int s) { return s >= 10; }, [](int& s) { s += 3; }, [](int s) { return s * 2; });
    assert(r == 24);
    assert(A::rollout(0, [](int) { return false; }, [](int& s) { s++; }, [](int s) { return s; }, 5) == 5);
    std::vector<int> ops{1, 2, 3, 4};
    auto add = [](int& s, int x) { s = s * 10 + x; };
    assert(A::replay(0, ops, add) == 1234 && A::replay(0, ops, add, 2) == 12);
    std::vector<int> seen;
    A::replay_each(0, ops, add, [&](std::size_t step, int s) { seen.push_back(static_cast<int>(step) * 10000 + s); });
    assert((seen == std::vector<int>{10001, 20012, 30123, 41234}));
  }
  {  // AHC-08: 合計 15 にするには 6..9 から始める必要がある
    A::Mcts<Pick, int> m;
    int mv = m.search(Pick{}, 3000, [](Pick s) {
      while (!s.is_terminal()) {
        auto mv2 = s.legal_moves();
        s.apply(mv2[A::random_index(mv2.size())]);
      }
      return s.sum == 15 ? 1.0 : 0.0;
    });
    assert(6 <= mv && mv <= 9);
  }
  {  // AHC-09
    std::vector<Seq> pop;
    for (int i = 0; i < 20; i++) pop.push_back(Seq{std::vector<int>(8, static_cast<int>(A::random_index(10)))});
    auto best = A::genetic_algorithm(
        pop, match,
        [](const Seq& a, const Seq& b) {
          Seq c = a;
          for (std::size_t i = 0; i < 8; i++) if (A::random_index(2)) c.a[i] = b.a[i];
          return c;
        },
        [](Seq& s) {
          if (A::random_index(2)) s.a[A::random_index(8)] = static_cast<int>(A::random_index(10));
        },
        [](long long g) { return g >= 300; }, 2, 3);
    assert(match(best) == 8);
  }
  {  // AHC-10: 位置 0..9 の隠れ値を推定。観測は「7 か否か」
    std::vector<int> init(1000);
    for (std::size_t i = 0; i < init.size(); i++) init[i] = static_cast<int>(i % 10);
    A::ParticleFilter<int> pf(init);
    pf.update([](int p) { return p == 7 ? 0.9 : 0.01; });
    double w7 = 0, sum = 0;
    for (std::size_t i = 0; i < pf.particles.size(); i++) {
      sum += pf.weights[i];
      if (pf.particles[i] == 7) w7 += pf.weights[i];
    }
    assert(std::abs(sum - 1) < 1e-9 && w7 > 0.9);
    assert(pf.effective_size() < 200);
    pf.resample();
    int c7 = static_cast<int>(std::count(pf.particles.begin(), pf.particles.end(), 7));
    assert(c7 > 850 && std::abs(pf.effective_size() - 1000) < 1e-6);
    pf.predict([](int& p) { p += 1; });
    assert(std::count(pf.particles.begin(), pf.particles.end(), 8) == c7);
    pf.update([](int) { return 0.0; });  // 全 0 → 一様
    assert(std::abs(pf.weights[0] - 0.001) < 1e-12);
  }
  {  // BEAM-03 / BEAM-04
    A::VisitedTable<int> vt;
    assert(vt.visit(5, 10) && !vt.visit(5, 10) && !vt.visit(5, 3) && vt.visit(5, 11) && vt.size() == 1);
    A::OpHistory<char> h;
    int r0 = h.add(-1, 'a');
    int r1 = h.add(r0, 'b');
    int r2 = h.add(r1, 'c');
    h.add(r0, 'x');
    assert((h.path(r2) == std::vector<char>{'a', 'b', 'c'}) && h.path(r0).size() == 1);
  }
  {  // BEAM-05: 幅十分なら全探索と一致
    for (int trial = 0; trial < 30; trial++) {
      const int d = 1 + static_cast<int>(A::random_index(9));
      BitState st;
      for (int i = 0; i < d; i++) st.w.push_back(static_cast<int>(A::random_index(11)) - 3);
      long long brute = -1000000;
      for (int m = 0; m < (1 << d); m++) {
        std::vector<int> bits;
        for (int i = 0; i < d; i++) bits.push_back(m >> i & 1);
        brute = std::max(brute, eval_bits(st.w, bits));
      }
      A::DiffBeamSearch<BitState, int> bs;
      auto ops = bs.run(st, 1 << d, d, trial % 2 == 0);
      assert(st.cur.empty() && st.score == 0);
      assert(static_cast<int>(ops.size()) == d && eval_bits(st.w, ops) == brute);
      auto narrow = bs.run(st, 2, d + 3);  // 深さが候補より多くても止まる
      assert(static_cast<int>(narrow.size()) == d && eval_bits(st.w, narrow) <= brute);
    }
    BitState st;
    st.w = {1};
    A::DiffBeamSearch<BitState, int> bs;
    assert(bs.run(st, 3, 0).empty());
  }
  {  // BEAM-06
    struct C {
      int score, cls;
      bool operator<(const C& o) const { return score < o.score; }
    };
    std::vector<C> cand{{9, 0}, {8, 0}, {7, 1}, {6, 0}, {5, 2}};
    auto r = A::diverse_select(cand, [](const C& c) { return c.cls; }, 1, 3);
    assert(r.size() == 3 && r[0].score == 9 && r[1].score == 7 && r[2].score == 5);
    auto f = A::diverse_select(cand, [](const C& c) { return c.cls; }, 1, 4);
    assert(f.size() == 4 && f[3].score == 8);
    auto nf = A::diverse_select(cand, [](const C& c) { return c.cls; }, 1, 4, false);
    assert(nf.size() == 3);
  }
  {  // BEAM-07
    assert(A::estimate_width(1000, 10, 2, 1, 1000) == 50);
    assert(A::estimate_width(1000, 10, 2, 1, 20) == 20 && A::estimate_width(1, 10, 2, 5, 20) == 5);
    A::BeamWidthController c(1, 500);
    assert(c.next(1000, 10) == 1);
    c.record(100, 50);  // 0.5 ms / 幅
    assert(c.next(1000, 10) == 200);
  }
  {  // BEAM-08
    std::vector<int> cand{5, 3, 8, 1, 9, 2};
    std::vector<std::pair<std::function<double(const int&)>, std::size_t>> stages{
        {[](const int& x) { return static_cast<double>(x); }, 4},          // 9 8 5 3
        {[](const int& x) { return static_cast<double>(x % 2); }, 2}};    // 奇数優先 → 9 5
    auto r = A::multi_stage_select(cand, stages);
    assert((r == std::vector<int>{9, 5}));
  }
  {  // BEAM-09
    auto best = A::chokudai_search(Path{0, 0}, 5, 2, [](long long r) { return r >= 50; });
    assert(best.depth == 5 && best.value == 10);
    auto none = A::chokudai_search(Path{0, 0}, 0, 1, [](long long) { return false; });
    assert(none.value == 0);
  }
  return 0;
}
