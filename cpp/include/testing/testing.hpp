#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/testing/testing.hpp

// TEST-01 小規模全探索との比較 / TEST-02 失敗 seed の再現 / TEST-03 反例の縮小 / TEST-04 ランダム木
// TEST-05 連結単純グラフ生成 / TEST-06 ランダム DAG / TEST-07 ランダム文字列 / TEST-08 浮動小数点の誤差判定
// TEST-09 マイクロベンチマーク
// （TEST-10 ヘッダ単体のコンパイル検査は scripts/check.sh、TEST-11 展開前後の比較は scripts/compare_bundle.sh）
//
// 乱数は環境によらず同じ列になる std::mt19937_64 を使う。Rng = std::mt19937_64。
// - find_counterexample(gen, naive, fast, trials, first_seed = 0)  seed = first_seed, first_seed + 1, … について
//   input = gen(rng)（rng は seed で初期化）を作り、naive(input) != fast(input) となった最初の {seed, input} を返す。
//   無ければ std::nullopt。同じ seed を gen_with_seed(gen, seed) に渡すと同じ入力を再現できる（TEST-02）
// - shrink(input, fails)  vector の入力から要素を消しても fails(入力) が真のままなら消す（区間削除を半分ずつ細かく）。
//   局所的に最小の失敗例を返す。fails(input) は真であること
// - random_tree(n, rng)  頂点 i (>= 1) を [0, i) のどれかにつなぎ、頂点番号をランダムに付け替えた n-1 辺。
//   一様分布ではない。O(n)
// - random_connected_graph(n, m, rng)  連結な単純無向グラフの辺列。n - 1 <= m <= n(n-1)/2。O(n²)
// - random_dag(n, m, rng)  ランダムな順列で前の頂点から後ろへ向かう m 本の辺（多重辺なし）。O(n²)
// - random_string(n, alphabet, rng)  alphabet の文字から一様に選んだ長さ n の文字列
// - approx_equal(a, b, abs_eps, rel_eps)  |a - b| <= max(abs_eps, rel_eps × max(|a|, |b|))
// - benchmark_ms(f, t = 7)  f を 1 回空回ししてから t 回測った時間の中央値（ミリ秒）

#include <algorithm>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace amentorimaru {
namespace testing {

/// 乱数器の型（std::mt19937_64）
using Rng = std::mt19937_64;

/// [lo, hi] の整数を返す。O(1)
inline int uniform_int(Rng& rng, int lo, int hi) {  // [lo, hi]
  assert(lo <= hi);
  return std::uniform_int_distribution<int>(lo, hi)(rng);
}

/// seed で初期化した乱数器で gen を呼んだ入力を返す（失敗 seed の再現）
template <typename Gen>
auto gen_with_seed(Gen gen, std::uint64_t seed) {
  Rng rng(seed);
  return gen(rng);
}

/// naive と fast の結果が違う最初の {seed, 入力} を返す（無ければ nullopt）。O(trials × 1 回の比較)
template <typename Gen, typename Naive, typename Fast>
auto find_counterexample(Gen gen, Naive naive, Fast fast, int trials, std::uint64_t first_seed = 0)
    -> std::optional<std::pair<std::uint64_t, decltype(gen(std::declval<Rng&>()))>> {
  for (int i = 0; i < trials; i++) {
    std::uint64_t seed = first_seed + static_cast<std::uint64_t>(i);
    auto input = gen_with_seed(gen, seed);
    if (!(naive(input) == fast(input))) return std::make_pair(seed, input);
  }
  return std::nullopt;
}

/// fails が真のまま要素を削って最小に近い失敗例を返す
template <typename T, typename Fails>
std::vector<T> shrink(std::vector<T> input, Fails fails) {
  std::size_t chunk = input.size() / 2;
  while (chunk >= 1) {
    bool removed = false;
    for (std::size_t start = 0; start + chunk <= input.size();) {
      std::vector<T> cand(input.begin(), input.begin() + static_cast<std::ptrdiff_t>(start));
      cand.insert(cand.end(), input.begin() + static_cast<std::ptrdiff_t>(start + chunk), input.end());
      if (fails(cand)) {
        input = std::move(cand);
        removed = true;
      } else {
        start += chunk;
      }
    }
    if (!removed) chunk /= 2;
  }
  return input;
}

/// n 頂点のランダムな木の辺を返す。O(n)
inline std::vector<std::pair<int, int>> random_tree(int n, Rng& rng) {
  assert(n >= 1);
  std::vector<int> label(static_cast<std::size_t>(n));
  std::iota(label.begin(), label.end(), 0);
  std::shuffle(label.begin(), label.end(), rng);
  std::vector<std::pair<int, int>> edges;
  for (int i = 1; i < n; i++) {
    int p = uniform_int(rng, 0, i - 1);
    edges.emplace_back(label[static_cast<std::size_t>(p)], label[static_cast<std::size_t>(i)]);
  }
  std::shuffle(edges.begin(), edges.end(), rng);
  return edges;
}

/// n 頂点 m 辺の連結な単純無向グラフの辺を返す。O(n²)
inline std::vector<std::pair<int, int>> random_connected_graph(int n, long long m, Rng& rng) {
  assert(n >= 1 && n - 1 <= m && m <= 1LL * n * (n - 1) / 2);
  auto edges = random_tree(n, rng);
  std::vector<std::vector<char>> used(static_cast<std::size_t>(n), std::vector<char>(static_cast<std::size_t>(n), 0));
  for (auto [a, b] : edges) used[static_cast<std::size_t>(a)][static_cast<std::size_t>(b)] = used[static_cast<std::size_t>(b)][static_cast<std::size_t>(a)] = 1;
  std::vector<std::pair<int, int>> cand;
  for (int a = 0; a < n; a++)
    for (int b = a + 1; b < n; b++)
      if (!used[static_cast<std::size_t>(a)][static_cast<std::size_t>(b)]) cand.emplace_back(a, b);
  std::shuffle(cand.begin(), cand.end(), rng);
  for (long long i = 0; static_cast<long long>(edges.size()) < m; i++) edges.push_back(cand[static_cast<std::size_t>(i)]);
  std::shuffle(edges.begin(), edges.end(), rng);
  return edges;
}

/// n 頂点 m 辺のランダム DAG の辺を返す。O(n²)
inline std::vector<std::pair<int, int>> random_dag(int n, long long m, Rng& rng) {
  assert(n >= 0 && 0 <= m && m <= 1LL * n * (n - 1) / 2);
  std::vector<int> order(static_cast<std::size_t>(n));
  std::iota(order.begin(), order.end(), 0);
  std::shuffle(order.begin(), order.end(), rng);
  std::vector<std::pair<int, int>> cand;
  for (int i = 0; i < n; i++)
    for (int j = i + 1; j < n; j++) cand.emplace_back(order[static_cast<std::size_t>(i)], order[static_cast<std::size_t>(j)]);
  std::shuffle(cand.begin(), cand.end(), rng);
  cand.resize(static_cast<std::size_t>(m));
  return cand;
}

/// alphabet の文字からなる長さ n の文字列を返す。O(n)
inline std::string random_string(int n, const std::string& alphabet, Rng& rng) {
  assert(n >= 0 && !alphabet.empty());
  std::string s(static_cast<std::size_t>(n), ' ');
  for (auto& ch : s) ch = alphabet[static_cast<std::size_t>(uniform_int(rng, 0, static_cast<int>(alphabet.size()) - 1))];
  return s;
}

/// 絶対誤差か相対誤差の範囲で等しいか。O(1)
inline bool approx_equal(double a, double b, double abs_eps, double rel_eps) {
  if (std::isnan(a) || std::isnan(b)) return false;
  if (a == b) return true;  // 同符号の無限大
  return std::abs(a - b) <= std::max(abs_eps, rel_eps * std::max(std::abs(a), std::abs(b)));
}

/// f を t 回測った時間の中央値（ミリ秒）を返す
template <typename F>
double benchmark_ms(F f, int t = 7) {
  assert(t >= 1);
  f();
  std::vector<double> ms;
  for (int i = 0; i < t; i++) {
    auto s = std::chrono::steady_clock::now();
    f();
    ms.push_back(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - s).count());
  }
  std::sort(ms.begin(), ms.end());
  return ms[ms.size() / 2];
}

}  // namespace testing
}  // namespace amentorimaru
// END cpp/include/testing/testing.hpp
