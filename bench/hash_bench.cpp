// HashSet / HashMap と std::unordered_set / unordered_map の比較（guide/fast.md の測定条件）
// g++ -std=c++20 -O2 bench/hash_bench.cpp && ./a.out
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <random>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "../cpp/include/data_structure/hash_table.hpp"

using u64 = std::uint64_t;
using ll = long long;

static std::vector<ll> keys_of(const std::string& kind, int n, u64 seed) {
  std::mt19937_64 mt(seed);
  std::vector<ll> v(n);
  for (int i = 0; i < n; i++) {
    if (kind == "seq") v[i] = i;
    else if (kind == "rand") v[i] = (ll)mt();
    else if (kind == "lowbits") v[i] = (ll)((u64)i << 20);  // 下位 20 bit が同じ
    else v[i] = (ll)(mt() % (u64)std::max(1, n / 100));  // 重複多数
  }
  return v;
}

template <typename F>
static double median_ms(F f, ll& sink) {
  std::vector<double> t;
  for (int r = 0; r < 8; r++) {  // 1 回目はウォームアップ
    auto s = std::chrono::steady_clock::now();
    sink += f();
    auto e = std::chrono::steady_clock::now();
    if (r) t.push_back(std::chrono::duration<double, std::milli>(e - s).count());
  }
  std::sort(t.begin(), t.end());
  return t[3];
}

template <typename Set>
static ll set_work(const std::vector<ll>& ins, const std::vector<ll>& miss, bool rsv, int phase) {
  Set s;
  if (rsv) s.reserve(ins.size());
  ll c = 0;
  for (ll x : ins) s.insert(x);
  if (phase == 0) return (ll)s.size();
  if (phase == 1) {
    for (ll x : ins) c += s.count(x);
    for (ll x : miss) c += s.count(x);
  } else {
    for (size_t i = 0; i < ins.size(); i += 2) s.erase(ins[i]);
    for (size_t i = 0; i < ins.size(); i += 2) s.insert(ins[i]);
    c += (ll)s.size();
  }
  return c;
}

template <typename Map>
static ll freq_work(const std::vector<ll>& ins, bool rsv) {
  Map m;
  if (rsv) m.reserve(ins.size());
  for (ll x : ins) ++m[x];
  ll c = 0;
  for (ll x : ins) c += m[x];
  return c;
}

int main() {
  ll sink = 0;
  std::printf("| 件数 | キー | reserve | 処理 | std (ms) | 自作 (ms) | std÷自作 |\n|---|---|---|---|---|---|---|\n");
  for (int n : {1000, 100000, 1000000}) {
    for (std::string kind : {"seq", "rand", "lowbits", "dup"}) {
      auto ins = keys_of(kind, n, 1);
      auto miss = keys_of("rand", n, 2);
      for (bool rsv : {false, true}) {
        const char* names[] = {"構築", "構築+検索(成功・失敗)", "構築+削除・再挿入"};
        for (int ph = 0; ph < 3; ph++) {
          double a = median_ms([&] { return set_work<std::unordered_set<ll>>(ins, miss, rsv, ph); }, sink);
          double b = median_ms([&] { return set_work<amentorimaru::HashSet<ll>>(ins, miss, rsv, ph); }, sink);
          std::printf("| %d | %s | %s | 集合 %s | %.3f | %.3f | %.2f |\n", n, kind.c_str(), rsv ? "あり" : "なし", names[ph], a, b, a / b);
        }
        double a = median_ms([&] { return freq_work<std::unordered_map<ll, ll>>(ins, rsv); }, sink);
        double b = median_ms([&] { return freq_work<amentorimaru::HashMap<ll, ll>>(ins, rsv); }, sink);
        std::printf("| %d | %s | %s | 辞書 頻度集計+検索 | %.3f | %.3f | %.2f |\n", n, kind.c_str(), rsv ? "あり" : "なし", a, b, a / b);
      }
    }
  }
  std::fprintf(stderr, "sink %lld\n", sink);
}
