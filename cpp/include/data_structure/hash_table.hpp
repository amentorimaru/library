#pragma once
// BEGIN https://github.com/amentorimaru/library/blob/main/cpp/include/data_structure/hash_table.hpp

// SEQ-11 HashSet / SEQ-09 HashMap（整数キー）
//
// キーは符号付き・符号なしの 32／64 bit 整数（全値を使用可能。空きはキーと別のフラグで管理）。
// 連続配列のオープンアドレス法、線形探索、負荷率 1/2 以下。削除は後続要素を詰める方式（削除印なし）。
// ハッシュは実行ごとに変わる奇数の乗数による乗算ハッシュの上位ビット（splitmix64 版より実測で高速）。
// ハッシュ値だけで一致と判定しない。
//
// 共通  reserve(n) size() empty() contains(k) erase(k) clear() と範囲 for
//       erase は削除できたときだけ真。検索・削除は期待 O(1)、挿入は期待償却 O(1)、最悪 O(容量)。
//       clear と reserve は O(容量)。走査順は不定。
// HashSet<K>     bool insert(k)      新規のときだけ真。走査で const K& を得る
// HashMap<K,V>   V& operator[](k)    未登録なら V{} で挿入
//                V* find(k)          挿入しない。未登録なら nullptr
//                bool insert(k, v)   新規なら挿入して真、既存なら変更せず偽
//                走査で std::pair<K,V>& を得る（first を書き換えない）
// 型を省略すると HashSet<long long>、HashMap<long long, long long>。HashMap<int> は HashMap<int, long long>。
// 挿入・削除・拡張の後は参照・ポインタ・イテレータを取り直す。

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <type_traits>
#include <utility>
#include <vector>

namespace amentorimaru {
namespace detail {

inline std::uint64_t hash_salt() {
  static const std::uint64_t salt =
      static_cast<std::uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count()) * 0x9E3779B97F4A7C15uLL +
      0x2545F4914F6CDD1DuLL;
  return salt;
}

inline std::uint64_t splitmix64(std::uint64_t x) {
  x += 0x9E3779B97F4A7C15uLL;
  x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9uLL;
  x = (x ^ (x >> 27)) * 0x94D049BB133111EBuLL;
  return x ^ (x >> 31);
}

// Slot は Key か std::pair<Key, V>
template <typename Key, typename Slot>
struct OpenHashTable {
  static_assert(std::is_integral<Key>::value && (sizeof(Key) == 4 || sizeof(Key) == 8),
                "key must be a 32 or 64 bit integer");

  std::vector<Slot> slots;
  std::vector<std::uint8_t> used;
  std::size_t mask = 0, count = 0;
  int shift = 64;
  std::uint64_t salt = splitmix64(hash_salt()) | 1;

  static const Key& key_of(const Slot& s) {
    if constexpr (std::is_same<Slot, Key>::value) {
      return s;
    } else {
      return s.first;
    }
  }

  std::size_t home(Key k) const {
    // 乗算ハッシュの上位ビット。salt は奇数
    return static_cast<std::size_t>((static_cast<std::uint64_t>(k) ^ (salt >> 1)) * salt >> shift);
  }

  // k の位置、無ければ挿入すべき空きスロットの位置。容量 > 0 が前提
  std::size_t locate(Key k) const {
    std::size_t i = home(k);
    while (used[i] && key_of(slots[i]) != k) i = (i + 1) & mask;
    return i;
  }

  void rebuild(std::size_t cap) {
    std::vector<Slot> old_slots(cap);
    std::vector<std::uint8_t> old_used(cap, 0);
    old_slots.swap(slots);
    old_used.swap(used);
    mask = cap - 1;
    shift = 64;
    while ((std::size_t{1} << (64 - shift)) < cap) --shift;
    for (std::size_t i = 0; i < old_used.size(); i++) {
      if (!old_used[i]) continue;
      std::size_t j = home(key_of(old_slots[i]));
      while (used[j]) j = (j + 1) & mask;
      slots[j] = std::move(old_slots[i]);
      used[j] = 1;
    }
  }

  static std::size_t capacity_for(std::size_t n) {
    std::size_t cap = 8;
    while (cap < 2 * n) cap <<= 1;
    return cap;
  }

  void reserve(std::size_t n) {
    std::size_t cap = capacity_for(n);
    if (cap > slots.size()) rebuild(cap);
  }

  // 挿入位置を確保して返す。first は新規なら真
  std::pair<std::size_t, bool> emplace_key(Key k) {
    if (2 * (count + 1) > slots.size()) {
      if (!slots.empty()) {
        std::size_t i = locate(k);
        if (used[i]) return {i, false};
      }
      rebuild(slots.empty() ? 8 : slots.size() * 2);
    }
    std::size_t i = locate(k);
    if (used[i]) return {i, false};
    used[i] = 1;
    ++count;
    return {i, true};
  }

  const Slot* find_slot(Key k) const {
    if (count == 0) return nullptr;
    std::size_t i = locate(k);
    return used[i] ? &slots[i] : nullptr;
  }

  bool erase(Key k) {
    if (count == 0) return false;
    std::size_t i = locate(k);
    if (!used[i]) return false;
    // 後続要素の移動（backward shift deletion）
    std::size_t j = i;
    while (true) {
      j = (j + 1) & mask;
      if (!used[j]) break;
      std::size_t h = home(key_of(slots[j]));
      // h が (i, j] の巡回区間に無ければ j を i に移せる
      bool in_range = i <= j ? (i < h && h <= j) : (i < h || h <= j);
      if (!in_range) {
        slots[i] = std::move(slots[j]);
        i = j;
      }
    }
    used[i] = 0;
    slots[i] = Slot();
    --count;
    return true;
  }

  void clear() {
    slots.assign(slots.size(), Slot());
    used.assign(used.size(), 0);
    count = 0;
  }

  template <typename Ref, typename Table>
  struct Iter {
    using iterator_category = std::forward_iterator_tag;
    using value_type = Slot;
    using difference_type = std::ptrdiff_t;
    using reference = Ref;
    using pointer = std::remove_reference_t<Ref>*;
    Table* t;
    std::size_t i;
    void skip() {
      while (i < t->used.size() && !t->used[i]) ++i;
    }
    Ref operator*() const { return t->slots[i]; }
    auto operator->() const { return &t->slots[i]; }
    Iter& operator++() {
      ++i;
      skip();
      return *this;
    }
    bool operator==(const Iter& o) const { return i == o.i; }
    bool operator!=(const Iter& o) const { return i != o.i; }
  };
};

}  // namespace detail

/// 整数キーのハッシュ集合（オープンアドレス法）
template <typename K = long long>
struct HashSet {
 private:
  using Table = detail::OpenHashTable<K, K>;
  Table t;

 public:
  using const_iterator = typename Table::template Iter<const K&, const Table>;
  using iterator = const_iterator;

  HashSet() = default;
  /// n 個分の容量を確保して作る。O(n)
  explicit HashSet(std::size_t n) { reserve(n); }
  /// n 個分の容量を確保する。O(容量)
  void reserve(std::size_t n) { t.reserve(n); }
  /// 要素数を返す。O(1)
  std::size_t size() const { return t.count; }
  /// 空か。O(1)
  bool empty() const { return t.count == 0; }
  /// k を含むか。期待 O(1)
  bool contains(K k) const { return t.find_slot(k) != nullptr; }
  /// k を含めば 1、なければ 0 を返す。期待 O(1)
  std::size_t count(K k) const { return contains(k) ? 1 : 0; }
  /// k を追加し、新規なら true。期待償却 O(1)
  bool insert(K k) {
    auto [i, fresh] = t.emplace_key(k);
    if (fresh) t.slots[i] = k;
    return fresh;
  }
  /// k を削除し、あれば true。期待 O(1)
  bool erase(K k) { return t.erase(k); }
  /// 全削除する。O(容量)
  void clear() { t.clear(); }
  /// 範囲 for 用（順序は不定）
  const_iterator begin() const {
    const_iterator it{&t, 0};
    it.skip();
    return it;
  }
  const_iterator end() const { return const_iterator{&t, t.used.size()}; }
};

/// 整数キーのハッシュマップ（オープンアドレス法）
template <typename K = long long, typename V = long long>
struct HashMap {
 private:
  using Slot = std::pair<K, V>;
  using Table = detail::OpenHashTable<K, Slot>;
  Table t;

 public:
  using iterator = typename Table::template Iter<Slot&, Table>;
  using const_iterator = typename Table::template Iter<const Slot&, const Table>;

  HashMap() = default;
  /// n 個分の容量を確保して作る。O(n)
  explicit HashMap(std::size_t n) { reserve(n); }
  /// n 個分の容量を確保する。O(容量)
  void reserve(std::size_t n) { t.reserve(n); }
  /// 要素数を返す。O(1)
  std::size_t size() const { return t.count; }
  /// 空か。O(1)
  bool empty() const { return t.count == 0; }
  /// k を含むか。期待 O(1)
  bool contains(K k) const { return t.find_slot(k) != nullptr; }
  /// k を含めば 1、なければ 0 を返す。期待 O(1)
  std::size_t count(K k) const { return contains(k) ? 1 : 0; }
  /// k の値へのポインタを返す（無ければ nullptr、挿入しない）。期待 O(1)
  V* find(K k) { return const_cast<V*>(std::as_const(*this).find(k)); }
  const V* find(K k) const {
    const Slot* s = t.find_slot(k);
    return s ? &s->second : nullptr;
  }
  /// k の値の参照を返す（無ければ V{} で挿入）。期待償却 O(1)
  V& operator[](K k) {
    auto [i, fresh] = t.emplace_key(k);
    if (fresh) t.slots[i] = Slot(k, V());
    return t.slots[i].second;
  }
  /// k が無ければ (k, v) を挿入して true、あれば何もせず false。期待償却 O(1)
  bool insert(K k, V v) {
    auto [i, fresh] = t.emplace_key(k);
    if (fresh) t.slots[i] = Slot(k, std::move(v));
    return fresh;
  }
  /// k を削除し、あれば true。期待 O(1)
  bool erase(K k) { return t.erase(k); }
  /// 全削除する。O(容量)
  void clear() { t.clear(); }
  /// 範囲 for 用（pair<K, V>&、順序は不定）
  iterator begin() {
    iterator it{&t, 0};
    it.skip();
    return it;
  }
  iterator end() { return iterator{&t, t.used.size()}; }
  const_iterator begin() const {
    const_iterator it{&t, 0};
    it.skip();
    return it;
  }
  const_iterator end() const { return const_iterator{&t, t.used.size()}; }
};

}  // namespace amentorimaru
// END cpp/include/data_structure/hash_table.hpp
