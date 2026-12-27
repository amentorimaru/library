#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/tree/static_top_tree.hpp

// ADV-08 Static Top Tree
//
// 根付き木を HLD で分け、重い道を compress、軽い子の束を rake で平衡に併合した高さ O(log n) の木を作る。
// クラスタは 2 種類
//   Path   上端の頂点と「下端の頂点の重い子へ続く穴」を持つ道状のクラスタ
//   Point  上端に親への辺を含む、穴のないクラスタ（軽い子 1 つ分の部分木 ＋ 親への辺）
// 利用者が渡す関数
//   vertex(v) -> Path                    軽い子を持たない頂点 v だけのクラスタ
//   add_vertex(Point p, v) -> Path       頂点 v とその軽い子たち p をまとめたクラスタ
//   compress(Path top, Path bottom) -> Path   top の穴に bottom をはめる
//   rake(Point a, Point b) -> Point      同じ親に付く 2 つの束の併合（可換・結合的）
//   add_edge(Path p) -> Point            p の穴を空にして、上端から親への辺を付ける
// StaticTopTree<Path, Point, ...> st(g, root, vertex, add_vertex, compress, rake, add_edge)
//   g は add_undirected_edge で作った木。whole()（別名 all()）は根のクラスタ（木全体の Path、穴は空）。
//   update(v) は頂点 v の情報を変えた後（関数が参照する外部の値を書き換えた後）に呼び、O(log n) 回の再計算をする。
//   構築 O(n)

#include <cassert>
#include <cstddef>
#include <vector>

#include "../graph/graph.hpp"
#include "hld.hpp"

namespace amentorimaru {

/// Static Top Tree（木 DP を頂点の更新ごとに O(log n) で再計算する）
template <typename Path, typename Point, typename Vertex, typename AddVertex, typename Compress, typename Rake,
          typename AddEdge>
struct StaticTopTree {
  enum Type { VERTEX, ADD_VERTEX, COMPRESS, RAKE, ADD_EDGE };
  struct Node {
    Type type;
    int l, r, p, v;  // v は VERTEX・ADD_VERTEX の頂点
  };
  HLD h;
  Vertex vertex;
  AddVertex add_vertex;
  Compress compress;
  Rake rake;
  AddEdge add_edge;
  std::vector<Node> nodes;
  std::vector<Path> path;
  std::vector<Point> point;
  std::vector<int> leaf;  // 頂点 → それを表す VERTEX・ADD_VERTEX 節点
  std::vector<std::vector<int>> light;
  int root_node = -1;

  /// 木 g、根、クラスタを作る 5 つの関数から作る。O(n)
  template <typename T>
  StaticTopTree(const Graph<T>& g, int root, Vertex vertex_, AddVertex add_vertex_, Compress compress_, Rake rake_,
                AddEdge add_edge_)
      : h(g, root), vertex(vertex_), add_vertex(add_vertex_), compress(compress_), rake(rake_), add_edge(add_edge_) {
    const std::size_t n = static_cast<std::size_t>(h.n);
    leaf.assign(n, -1);
    light.assign(n, {});
    for (int v = 0; v < h.n; v++) {
      const int p = h.parent[static_cast<std::size_t>(v)];
      if (p >= 0 && h.heavy[static_cast<std::size_t>(p)] != v) light[static_cast<std::size_t>(p)].push_back(v);
    }
    root_node = build_path(root);
    path.resize(nodes.size());
    point.resize(nodes.size());
    // 子が先に来るよう番号の小さい順に計算（節点は子を作ってから親を作る）
    for (std::size_t i = 0; i < nodes.size(); i++) calc(static_cast<int>(i));
  }

  int make(Type type, int l, int r, int v) {
    nodes.push_back(Node{type, l, r, -1, v});
    const int id = static_cast<int>(nodes.size()) - 1;
    if (l >= 0) nodes[static_cast<std::size_t>(l)].p = id;
    if (r >= 0) nodes[static_cast<std::size_t>(r)].p = id;
    return id;
  }
  // ids[lo, hi) を重み w で平衡に併合
  int merge(const std::vector<int>& ids, const std::vector<int>& w, std::size_t lo, std::size_t hi, Type type) {
    if (hi - lo == 1) return ids[lo];
    long long total = 0;
    for (std::size_t i = lo; i < hi; i++) total += w[i];
    long long acc = 0;
    std::size_t mid = lo + 1;
    for (std::size_t i = lo; i + 1 < hi; i++) {
      acc += w[i];
      mid = i + 1;
      if (2 * acc >= total) break;
    }
    const int a = merge(ids, w, lo, mid, type), b = merge(ids, w, mid, hi, type);
    return make(type, a, b, -1);
  }
  int build_path(int top) {
    std::vector<int> ids, w;
    for (int v = top; v >= 0; v = h.heavy[static_cast<std::size_t>(v)]) {
      const std::size_t vi = static_cast<std::size_t>(v);
      int node;
      if (light[vi].empty()) {
        node = make(VERTEX, -1, -1, v);
      } else {
        std::vector<int> pts, pw;
        for (int c : light[vi]) {
          pts.push_back(make(ADD_EDGE, build_path(c), -1, -1));
          pw.push_back(h.size[static_cast<std::size_t>(c)]);
        }
        node = make(ADD_VERTEX, merge(pts, pw, 0, pts.size(), RAKE), -1, v);
      }
      leaf[vi] = node;
      ids.push_back(node);
      const int hv = h.heavy[vi];
      w.push_back(h.size[vi] - (hv >= 0 ? h.size[static_cast<std::size_t>(hv)] : 0));
    }
    return merge(ids, w, 0, ids.size(), COMPRESS);
  }
  void calc(int id) {
    const Node& nd = nodes[static_cast<std::size_t>(id)];
    const std::size_t i = static_cast<std::size_t>(id);
    switch (nd.type) {
      case VERTEX: path[i] = vertex(nd.v); break;
      case ADD_VERTEX: path[i] = add_vertex(point[static_cast<std::size_t>(nd.l)], nd.v); break;
      case COMPRESS: path[i] = compress(path[static_cast<std::size_t>(nd.l)], path[static_cast<std::size_t>(nd.r)]); break;
      case RAKE: point[i] = rake(point[static_cast<std::size_t>(nd.l)], point[static_cast<std::size_t>(nd.r)]); break;
      case ADD_EDGE: point[i] = add_edge(path[static_cast<std::size_t>(nd.l)]); break;
    }
  }
  /// 頂点 v の情報を変えた後に呼んで再計算する。O(log n)
  void update(int v) {
    for (int id = leaf[static_cast<std::size_t>(v)]; id >= 0; id = nodes[static_cast<std::size_t>(id)].p) calc(id);
  }
  /// 木全体のクラスタを返す。O(1)
  const Path& whole() const { return path[static_cast<std::size_t>(root_node)]; }
  /// whole() と同じ。all マクロがあるときは (st.all)() と呼ぶか whole() を使う。O(1)
  const Path& (all)() const { return whole(); }
};

/// 型引数を推論して StaticTopTree を作る。O(n)
template <typename Path, typename Point, typename T, typename Vertex, typename AddVertex, typename Compress,
          typename Rake, typename AddEdge>
StaticTopTree<Path, Point, Vertex, AddVertex, Compress, Rake, AddEdge> make_static_top_tree(
    const Graph<T>& g, int root, Vertex vertex, AddVertex add_vertex, Compress compress, Rake rake, AddEdge add_edge) {
  return StaticTopTree<Path, Point, Vertex, AddVertex, Compress, Rake, AddEdge>(g, root, vertex, add_vertex, compress,
                                                                                rake, add_edge);
}

}  // namespace amentorimaru
// END cpp/include/tree/static_top_tree.hpp
