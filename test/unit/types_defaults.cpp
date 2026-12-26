#undef NDEBUG
// guide/types.md の受け入れ条件（型引数の既定・推論、行列の整数除算・不要な二乗、剰余 API の既定法）
#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <type_traits>
#include <vector>

#include <sstream>

#include "../../cpp/include/array/prefix_sum.hpp"
#include "../../cpp/include/base/base.hpp"
#include "../../cpp/include/data_structure/collections.hpp"
#include "../../cpp/include/data_structure/multi.hpp"
#include "../../cpp/include/dp/dp_extra.hpp"
#include "../../cpp/include/dp/optimization.hpp"
#include "../../cpp/include/data_structure/segtree.hpp"
#include "../../cpp/include/data_structure/wavelet.hpp"
#include "../../cpp/include/geometry/circle.hpp"
#include "../../cpp/include/geometry/geometry.hpp"
#include "../../cpp/include/graph/flow.hpp"
#include "../../cpp/include/io/io.hpp"
#include "../../cpp/include/math/game.hpp"
#include "../../cpp/include/data_structure/fenwick.hpp"
#include "../../cpp/include/data_structure/hash_table.hpp"
#include "../../cpp/include/graph/graph.hpp"
#include "../../cpp/include/graph/weighted_dsu.hpp"
#include "../../cpp/include/math/combinatorics.hpp"
#include "../../cpp/include/math/matrix.hpp"
#include "../../cpp/include/math/modint.hpp"

namespace am = amentorimaru;
static std::mt19937_64 mt(7);

static long long perm_det(const std::vector<std::vector<long long>>& a) {
  std::size_t n = a.size();
  std::vector<std::size_t> p(n);
  std::iota(p.begin(), p.end(), std::size_t{0});
  long long res = 0;
  do {
    long long prod = 1;
    for (std::size_t i = 0; i < n; i++) prod *= a[i][p[i]];
    int inv = 0;
    for (std::size_t i = 0; i < n; i++)
      for (std::size_t j = i + 1; j < n; j++)
        if (p[i] > p[j]) inv++;
    res += (inv % 2 ? -prod : prod);
  } while (std::next_permutation(p.begin(), p.end()));
  return res;
}

// 置換展開を符号なしの剰余演算で（2^w を法とする真の行列式）
template <typename U>
static U perm_det_wrap(const std::vector<std::vector<U>>& a) {
  std::size_t n = a.size();
  std::vector<std::size_t> p(n);
  std::iota(p.begin(), p.end(), std::size_t{0});
  U res = U(0);
  do {
    U prod = U(1);
    for (std::size_t i = 0; i < n; i++) prod = static_cast<U>(prod * a[i][p[i]]);
    int inv = 0;
    for (std::size_t i = 0; i < n; i++)
      for (std::size_t j = i + 1; j < n; j++)
        if (p[i] > p[j]) inv++;
    res = static_cast<U>(inv % 2 ? res - prod : res + prod);
  } while (std::next_permutation(p.begin(), p.end()));
  return res;
}

// T の行列式を、計算幅 W（unsigned int 以上）の置換展開と比較する
template <typename T, typename U, typename W>
static void det_vs_perm(int iters, bool small) {
  for (int it = 0; it < iters; it++) {
    std::size_t n = static_cast<std::size_t>(mt() % 6) + 1;
    std::vector<std::vector<T>> a(n, std::vector<T>(n));
    std::vector<std::vector<W>> w(n, std::vector<W>(n));
    for (std::size_t i = 0; i < n; i++)
      for (std::size_t j = 0; j < n; j++) {
        unsigned __int128 r = (static_cast<unsigned __int128>(mt()) << 64) | mt();
        if (small) r = static_cast<unsigned __int128>(mt() % 9);       // 0..8（2 の倍数が多く、軸選びを試す）
        if (it % 4 == 0) r = static_cast<unsigned __int128>(mt() % 2) * 2;  // 偶数だけ
        a[i][j] = static_cast<T>(static_cast<U>(r));
        w[i][j] = static_cast<W>(static_cast<U>(a[i][j]));
      }
    if (it % 9 == 0 && n >= 2) a[1] = a[0], w[1] = w[0];
    const T got = am::determinant(am::Matrix<T>(a));
    const T want = static_cast<T>(static_cast<U>(perm_det_wrap(w)));
    assert(got == want);
  }
}

static void review_fixes() {
  // Matrix<int>：真の値は int に収まるが途中の積が int を超える
  am::Matrix<int> mi(std::vector<std::vector<int>>{{50000, 49999}, {50001, 50000}});
  assert(am::determinant(mi) == 1);
  am::Matrix<int> mi3(std::vector<std::vector<int>>{{46341, 46340, 1}, {46340, 46341, 0}, {7, 0, 1}});
  assert(am::determinant(mi3) == -231706);  // 7·(0 - 46341) + (46341² - 46340²)
  // 各整数型（__int128 系・符号なし・幅の狭い型を含む）。真の値の 2^w による剰余と一致する
  for (bool small : {false, true}) {
    det_vs_perm<int, unsigned, unsigned>(200, small);
    det_vs_perm<unsigned, unsigned, unsigned>(200, small);
    det_vs_perm<long long, unsigned long long, unsigned long long>(200, small);
    det_vs_perm<unsigned long long, unsigned long long, unsigned long long>(200, small);
    det_vs_perm<__int128, unsigned __int128, unsigned __int128>(200, small);
    det_vs_perm<unsigned __int128, unsigned __int128, unsigned __int128>(200, small);
    det_vs_perm<short, unsigned short, unsigned>(200, small);
    det_vs_perm<unsigned char, unsigned char, unsigned>(200, small);
  }
  // 符号なしの具体例：[[2,1],[1,1]] は 1、[[1,2],[3,4]] は -2 ≡ 2^64 - 2
  am::Matrix<unsigned long long> mu(std::vector<std::vector<unsigned long long>>{{2, 1}, {1, 1}});
  assert(am::determinant(mu) == 1ULL);
  am::Matrix<unsigned long long> mu2(std::vector<std::vector<unsigned long long>>{{1, 2}, {3, 4}});
  assert(am::determinant(mu2) == ~0ULL - 1);
  am::Matrix<__int128> m128(std::vector<std::vector<__int128>>{{2, 1}, {1, 1}});
  assert(am::determinant(m128) == 1);
  static_assert(am::mat_detail::int_like_v<__int128> && am::mat_detail::int_like_v<unsigned __int128>);
  static_assert(!am::mat_detail::field_like_v<__int128>);
  // 0×0 の逆行列
  auto e0 = am::inverse(am::Matrix<double>(0, 0));
  assert(e0 && e0->rows() == 0 && e0->cols() == 0);
  auto e1 = am::inverse(am::ModMatrix<>(0, 0));
  assert(e1 && e1->rows() == 0);
  // power_sum：法が k + 2 以下でも正しい
  assert(am::power_sum<am::StaticModInt<5>>(6, 3).val() == 441 % 5);
  auto brute = [](long long N, int k, unsigned p) {
    unsigned long long s = 0;
    for (long long i = 1; i <= N; i++) {
      unsigned long long t = 1;
      for (int j = 0; j < k; j++) t = t * static_cast<unsigned long long>(i % p) % p;
      s = (s + t) % p;
    }
    return static_cast<unsigned>(s);
  };
  for (long long N = 0; N <= 40; N++)
    for (int k = 0; k <= 8; k++) {
      assert(am::power_sum<am::StaticModInt<2>>(N, k).val() == brute(N, k, 2));
      assert(am::power_sum<am::StaticModInt<3>>(N, k).val() == brute(N, k, 3));
      assert(am::power_sum<am::StaticModInt<5>>(N, k).val() == brute(N, k, 5));
      assert(am::power_sum<am::StaticModInt<7>>(N, k).val() == brute(N, k, 7));
      assert(am::power_sum<am::StaticModInt<11>>(N, k).val() == brute(N, k, 11));
      assert(am::power_sum(N, k).val() == brute(N, k, 998244353));
    }
  assert(am::power_sum<am::StaticModInt<5>>(1000000000000LL, 3).val() == 0);  // (N(N+1)/2)^2、N ≡ 0 (mod 5)
}

static void acceptance() {
  using namespace amentorimaru;
  Graph g(4);
  Graph<double> weighted(4);
  WeightedDSU d(4);
  Fenwick bit(4);
  Fenwick<int> small(4);
  HashSet seen;
  HashMap freq;
  HashMap<int> by_id;
  HashMap<int, double> score;
  std::vector<int> a{2000000000, 2000000000};
  PrefixSum sums(a);
  Fenwick from_array(a);
  static_assert(std::is_same_v<decltype(g), Graph<long long>>);
  static_assert(std::is_same_v<decltype(weighted), Graph<double>>);
  static_assert(std::is_same_v<decltype(d), WeightedDSU<long long>>);
  static_assert(std::is_same_v<decltype(bit), Fenwick<long long>>);
  static_assert(std::is_same_v<decltype(small), Fenwick<int>>);
  static_assert(std::is_same_v<decltype(seen), HashSet<long long>>);
  static_assert(std::is_same_v<decltype(freq), HashMap<long long, long long>>);
  static_assert(std::is_same_v<decltype(by_id), HashMap<int, long long>>);
  static_assert(std::is_same_v<decltype(score), HashMap<int, double>>);
  static_assert(std::is_same_v<decltype(sums), PrefixSum<long long>>);
  static_assert(std::is_same_v<decltype(from_array), Fenwick<long long>>);
  assert(sums.sum(0, 2) == 4000000000LL);
  assert(from_array.sum(0, 2) == 4000000000LL);
  seen.insert(-(1LL << 62));
  assert(seen.contains(-(1LL << 62)));
  freq[1LL << 40] += 3000000000LL;
  assert(freq[1LL << 40] == 3000000000LL);
  d.merge(0, 1, 3000000000LL);
  assert(*d.diff(0, 1) == 3000000000LL);
  bit.add(3, 1LL << 50);
  assert(bit.sum(4) == 1LL << 50);

  // 推論：double は double、unsigned long long は unsigned long long、明示指定は優先
  std::vector<double> dv{0.5, 0.25};
  PrefixSum ds(dv);
  static_assert(std::is_same_v<decltype(ds), PrefixSum<double>>);
  std::vector<unsigned long long> uv{1ULL << 63, 1};
  Fenwick uf(uv);
  static_assert(std::is_same_v<decltype(uf), Fenwick<unsigned long long>>);
  std::vector<am::modint998244353> mv{1, 2};
  PrefixSum ms(mv);
  static_assert(std::is_same_v<decltype(ms), PrefixSum<am::modint998244353>>);
  PrefixSum<int> is(std::vector<int>{1, 2});
  static_assert(std::is_same_v<decltype(is), PrefixSum<int>>);
  std::vector<std::vector<int>> grid{{2000000000, 2000000000}, {2000000000, 2000000000}};
  PrefixSum2D p2(grid);
  static_assert(std::is_same_v<decltype(p2), PrefixSum2D<long long>>);
  assert(p2.sum(0, 0, 2, 2) == 8000000000LL);
  Imos im(3);
  static_assert(std::is_same_v<decltype(im), Imos<long long>>);
  RangeAddFenwick raf(3);
  static_assert(std::is_same_v<decltype(raf), RangeAddFenwick<long long>>);
}

static void matrices() {
  am::Matrix a(2, 3);
  am::Matrix b(2, 3, 0.5);
  am::Matrix<> c(2, 3, 0);
  am::Matrix<am::modint998244353> dm(2, 2);
  am::SparseMatrix s(5, 8);
  am::FixedMatrix<double, 3> f;
  am::StaticMatrix<3> g;
  auto id = am::Matrix<>::identity(3);
  am::Matrix e(std::vector<std::vector<int>>{{1, 2}});
  static_assert(std::is_same_v<decltype(a), am::Matrix<long long>>);
  static_assert(std::is_same_v<decltype(b), am::Matrix<double>>);
  static_assert(std::is_same_v<decltype(c), am::Matrix<long long>>);
  static_assert(std::is_same_v<decltype(s), am::SparseMatrix<long long>>);
  static_assert(std::is_same_v<decltype(g), am::FixedMatrix<long long, 3>>);
  static_assert(std::is_same_v<decltype(id), am::Matrix<long long>>);
  static_assert(std::is_same_v<decltype(e), am::Matrix<int>>);
  static_assert(std::is_same_v<am::ModMatrix<>, am::Matrix<am::modint998244353>>);
  static_assert(std::is_same_v<am::ModMatrix<1000000007>, am::Matrix<am::modint1000000007>>);
  (void)f;
  assert(a.rows() == 2 && a.cols() == 3 && b[1][2] == 0.5 && id[2][2] == 1 && id[0][1] == 0);

  // [[2,1],[1,1]] の行列式はどの型でも 1
  am::Matrix<long long> ml(std::vector<std::vector<long long>>{{2, 1}, {1, 1}});
  assert(am::determinant(ml) == 1);
  am::Matrix<double> md(std::vector<std::vector<double>>{{2, 1}, {1, 1}});
  assert(std::abs(am::determinant(md) - 1) < 1e-9);
  dm.a = {{2, 1}, {1, 1}};
  assert(am::determinant(dm) == am::modint998244353(1));
  assert(dm.pow(2)[0][0] == am::modint998244353(5));
  am::ModMatrix<1000000007> m7(2, 2);
  m7.a = {{2, 1}, {1, 1}};
  assert(am::determinant(m7) == am::modint1000000007(1));
  auto inv7 = am::inverse(m7);
  assert(inv7 && (*inv7)[0][0] == am::modint1000000007(1) && (*inv7)[0][1] == am::modint1000000007(-1));
  auto inv9 = am::inverse(dm);
  assert(inv9 && (*inv9)[1][1] == am::modint998244353(2));
  assert(am::determinant(am::Matrix<long long>(0, 0)) == 1);

  // Bareiss（整数の行列式）を置換展開と比較
  for (int it = 0; it < 300; it++) {
    std::size_t n = static_cast<std::size_t>(mt() % 6) + 1;
    std::vector<std::vector<long long>> v(n, std::vector<long long>(n));
    for (auto& r : v)
      for (auto& x : r) x = static_cast<long long>(mt() % 21) - 10;
    if (it % 5 == 0) v[n - 1] = v[0];  // 特異
    if (it % 7 == 0)
      for (auto& x : v[0]) x = 0;  // 先頭行が 0（行交換が要る）
    assert(am::determinant(am::Matrix<long long>(v)) == perm_det(v));
    std::vector<std::vector<int>> vi(n, std::vector<int>(n));
    for (std::size_t i = 0; i < n; i++)
      for (std::size_t j = 0; j < n; j++) vi[i][j] = static_cast<int>(v[i][j]);
    assert(am::determinant(am::Matrix(vi)) == perm_det(v));
  }

  // pow(0)・pow(1) で不要な二乗をしない（UBSan で検査）
  am::Matrix<long long> big(1, 1, 4000000000LL);
  assert(big.pow(0)[0][0] == 1);
  assert(big.pow(1)[0][0] == 4000000000LL);
  am::FixedMatrix<long long, 1> fb;
  fb[0][0] = 4000000000LL;
  assert(fb.pow(0)[0][0] == 1);
  assert(fb.pow(1)[0][0] == 4000000000LL);
  am::Matrix<long long> fib(std::vector<std::vector<long long>>{{1, 1}, {1, 0}});
  assert(fib.pow(90)[0][1] == 2880067194370816120LL);  // F(90)。F(92) を超える二乗をしない
}

static void mods() {
  static_assert(std::is_same_v<am::StaticModInt<>, am::modint998244353>);
  using mint = am::modint998244353;
  am::Factorials<mint> fm(10);
  assert(fm.C(10, 3).val() == 120);
  assert(mint(-1).val() == 998244352);
  assert(am::modint1000000007(-1).val() == 1000000006);
  assert(am::StaticModInt<17>(20).val() == 3);
  am::modint::set_mod(13);
  assert(am::modint(20).val() == 7);
  assert(mint(20).val() == 20);
  am::Factorials f(10);
  static_assert(std::is_same_v<decltype(f), am::Factorials<mint>>);
  assert(f.C(10, 3).val() == 120);
  assert(f.fact(10).val() == 3628800);
  auto bl = am::binom_large_n(10, 3);
  static_assert(std::is_same_v<decltype(bl), mint>);
  assert(bl.val() == 120);
  am::Factorials<am::modint1000000007> f7(5);
  assert(f7.C(5, 2).val() == 10);
}

// NEXT.md 第2回 5：集成体の推論を C++17・C++20 で揃える
static void aggregates() {
  am::Point2 p{50000, 0};
  am::Point3 q{1, 2, 3};
  am::LinearFractional f{1, 2, 3, 4};
  static_assert(std::is_same_v<decltype(p), am::Point2<long long>>);
  static_assert(std::is_same_v<decltype(q), am::Point3<long long>>);
  static_assert(std::is_same_v<decltype(f), am::LinearFractional<long long>>);
  assert(am::cross(p, am::Point2{0, 50000}) == 2500000000LL);
  am::Point2 pd{0.5, 1.5};
  am::Point3 qd{0.5, 1.0, 2.0};
  am::LinearFractional fd{1.0, 0.0, 0.0, 1.0};
  static_assert(std::is_same_v<decltype(pd), am::PointD>);
  static_assert(std::is_same_v<decltype(qd), am::Point3<double>>);
  static_assert(std::is_same_v<decltype(fd), am::LinearFractional<double>>);
  am::Point2 mixed{1, 0.5};
  static_assert(std::is_same_v<decltype(mixed), am::PointD>);
  am::Point2<int> pi{3, 4};  // 明示はその型
  static_assert(std::is_same_v<decltype(pi.x), int>);
  assert(am::cross(pi, am::Point2<int>{1, 0}) == -4);
  am::PointD d0{1, 2};
  assert(d0.x == 1.0);
  am::Point2 copy = p;
  static_assert(std::is_same_v<decltype(copy), am::Point2<long long>>);
  am::Point2 def{};
  static_assert(std::is_same_v<decltype(def), am::Point2<long long>>);
  // NEXT.md 第2回 1・4（型だけ。値は range.cpp・multi_offline.cpp）
  std::vector<int> big{2000000000, 2000000000};
  am::RangeAssignSum ras(big);
  am::RangeAffineSum raf(big);
  static_assert(std::is_same_v<decltype(ras), am::RangeAssignSum<long long>>);
  static_assert(std::is_same_v<decltype(raf), am::RangeAffineSum<long long>>);
  assert(ras.sum(0, 2) == 4000000000LL && raf.sum(0, 2) == 4000000000LL);
  am::WeightedWaveletMatrix wm(std::vector<int>{1, 2}, big);
  static_assert(std::is_same_v<decltype(wm), am::WeightedWaveletMatrix<int, long long>>);
  assert(wm.sum(0, 2, 0, 3) == 4000000000LL);
}

static void others() {
  am::MaxFlow mf(2);
  static_assert(std::is_same_v<decltype(mf), am::MaxFlow<long long>>);
  mf.add_edge(0, 1, 5000000000LL);
  assert(mf.flow(0, 1) == 5000000000LL);
  am::MinCostFlow mcf(2);
  static_assert(std::is_same_v<decltype(mcf), am::MinCostFlow<long long, long long>>);
  am::LiChaoTree lc(0, 10);
  static_assert(std::is_same_v<decltype(lc), am::LiChaoTree<long long>>);
  am::SlopeTrick st;
  static_assert(std::is_same_v<decltype(st), am::SlopeTrick<long long>>);
  am::MedianKeeper mk;
  static_assert(std::is_same_v<decltype(mk), am::MedianKeeper<long long>>);
  am::Fenwick2D f2(2, 2);
  static_assert(std::is_same_v<decltype(f2), am::Fenwick2D<long long>>);
  static_assert(std::is_same_v<am::Point2<>, am::Point2<long long>>);
  static_assert(std::is_same_v<am::LinearFractional<>, am::LinearFractional<long long>>);
  static_assert(am::infinity() == am::infinity<long long>());
  std::istringstream in("5000000000 1 2");
  assert(am::read(in) == 5000000000LL);
  auto v = am::read_vec(2, in);
  static_assert(std::is_same_v<decltype(v), std::vector<long long>>);
  // int を返す cost でも 64 bit で足す
  auto kd = am::knuth_dp(4, [](int, int) { return 2000000000; });
  static_assert(std::is_same_v<decltype(kd), long long>);
  assert(kd == 6000000000LL);  // 長さ 2 以上の区間が 3 つ
  auto kd_int = am::knuth_dp<int>(2, [](int, int) { return 3; });
  static_assert(std::is_same_v<decltype(kd_int), int>);
  auto idp = am::interval_dp(3, [](int, int, int) { return 2000000000; });
  static_assert(std::is_same_v<decltype(idp), std::vector<std::vector<long long>>>);
  assert(idp[0][3] == 4000000000LL);
  auto ls = am::larsch(3, [](int i, int j) { return (j - i) * (j - i); });
  static_assert(std::is_same_v<decltype(ls), std::vector<long long>>);
  assert(ls[2] == 2);
  assert(am::fibonacci(10).first == 55);
}

int main() {
  review_fixes();
  acceptance();
  others();
  aggregates();
  matrices();
  mods();
}
