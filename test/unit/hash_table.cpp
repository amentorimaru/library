#undef NDEBUG
#include "../../cpp/include/data_structure/hash_table.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <map>
#include <random>
#include <set>
#include <vector>

namespace A = amentorimaru;

template <typename K>
void differential(std::uint32_t seed, int ops, K lo_mask) {
  std::mt19937_64 mt(seed);
  A::HashSet<K> hs;
  A::HashMap<K, long long> hm;
  std::set<K> rs;
  std::map<K, long long> rm;
  std::vector<K> special = {0, 1, static_cast<K>(-1), std::numeric_limits<K>::min(), std::numeric_limits<K>::max()};
  auto key = [&]() -> K {
    switch (mt() % 4) {
      case 0: return special[mt() % special.size()];
      case 1: return static_cast<K>(mt() % 64);
      case 2: return static_cast<K>(static_cast<K>(mt() % 64) << (sizeof(K) * 8 - 8)) | lo_mask;  // 下位ビットが同じ
      default: return static_cast<K>(mt());
    }
  };
  for (int it = 0; it < ops; it++) {
    K k = key();
    switch (mt() % 7) {
      case 0:
      case 1: assert(hs.insert(k) == rs.insert(k).second); break;
      case 2: assert(hs.erase(k) == (rs.erase(k) == 1)); break;
      case 3: assert(hs.contains(k) == (rs.count(k) == 1)); break;
      case 4: {
        long long d = static_cast<long long>(mt() % 10);
        hm[k] += d;
        rm[k] += d;
        break;
      }
      case 5: assert(hm.erase(k) == (rm.erase(k) == 1)); break;
      default: {
        auto* p = hm.find(k);
        auto r = rm.find(k);
        assert((p == nullptr) == (r == rm.end()));
        if (p) assert(*p == r->second);
        bool fresh = hm.insert(k, 7);
        assert(fresh == rm.emplace(k, 7).second);
      }
    }
    assert(hs.size() == rs.size() && hm.size() == rm.size());
    if (it % 997 == 0 || it == ops - 1) {
      std::vector<K> got(hs.begin(), hs.end());
      std::sort(got.begin(), got.end());
      assert(got == std::vector<K>(rs.begin(), rs.end()));
      std::vector<std::pair<K, long long>> gm;
      for (auto& [kk, v] : hm) gm.emplace_back(kk, v);
      std::sort(gm.begin(), gm.end());
      using PV = std::vector<std::pair<K, long long>>;
      assert(gm == PV(rm.begin(), rm.end()));
    }
    if (it % 5000 == 4999) {
      hs.clear(), rs.clear();
      assert(hs.empty() && !hs.contains(k));
    }
  }
}

int main() {
  {  // 使用例（guide/fast.md）
    A::HashSet<long long> seen;
    A::HashMap<long long, int> count;
    seen.reserve(4);
    count.reserve(4);
    std::vector<long long> first;
    for (long long x : {7, 2, 7, -1}) {
      if (seen.insert(x)) first.push_back(x);
      ++count[x];
    }
    assert((first == std::vector<long long>{7, 2, -1}));
    assert(seen.size() == 3 && count[7] == 2);
    assert(!count.contains(9) && count.find(9) == nullptr && count.size() == 3);
  }
  {  // 空
    A::HashSet<int> s;
    assert(s.empty() && !s.contains(0) && !s.erase(0) && s.begin() == s.end());
    const A::HashMap<unsigned, int> m;
    assert(m.find(3u) == nullptr && m.begin() == m.end());
  }
  {  // 拡張直後、削除後の再挿入
    A::HashSet<std::uint64_t> s;
    for (std::uint64_t i = 0; i < 100000; i++) assert(s.insert(i * 0x100000000uLL));
    assert(s.size() == 100000);
    for (std::uint64_t i = 0; i < 100000; i += 2) assert(s.erase(i * 0x100000000uLL));
    for (std::uint64_t i = 0; i < 100000; i++) assert(s.contains(i * 0x100000000uLL) == (i % 2 == 1));
    for (std::uint64_t i = 0; i < 100000; i += 2) assert(s.insert(i * 0x100000000uLL));
    assert(s.size() == 100000);
  }
  // 小容量で衝突列の先頭・中央削除と折り返しを多く起こす乱択差分
  for (std::uint32_t seed = 0; seed < 30; seed++) {
    differential<int>(seed, 20000, 5);
    differential<unsigned>(seed, 20000, 3u);
    differential<long long>(seed, 20000, 1LL);
    differential<unsigned long long>(seed, 20000, 0uLL);
  }
  std::puts("hash_table: ok");
}
