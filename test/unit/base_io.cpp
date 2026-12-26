#undef NDEBUG
#include <cassert>
#include <climits>
#include <cstdio>
#include <limits>
#include <sstream>
#include <string>

#include "../../cpp/include/base/base.hpp"
#include "../../cpp/include/io/io.hpp"
#include "../../cpp/include/math/integer.hpp"

namespace A = amentorimaru;

int main() {
  // BASE-01
  static_assert(A::INF32 == 1073741823 && A::INF64 == 4611686018427387903LL);
  static_assert(A::INF64 + A::INF64 > 0 && A::INF32 + A::INF32 > 0);
  static_assert(A::infinity<double>() > 1e300);
  // BASE-02（guide の例）
  int d = 10;
  assert(A::chmin(d, 7) && d == 7);
  assert(!A::chmin(d, 8) && d == 7);
  assert(!A::chmin(d, 7) && A::chmax(d, 9) && d == 9 && !A::chmax(d, 9));
  long long L = 5;
  assert(A::chmax(L, 6) && L == 6);

  // IO-03
  const __int128 MIN128 = static_cast<__int128>(static_cast<unsigned __int128>(1) << 127);
  const __int128 MAX128 = ~MIN128;
  assert(A::to_string(MIN128) == "-170141183460469231731687303715884105728");
  assert(A::to_string(MAX128) == "170141183460469231731687303715884105727");
  assert(A::to_string(static_cast<__int128>(0)) == "0");
  assert(A::to_string(~static_cast<unsigned __int128>(0)) == "340282366920938463463374607431768211455");
  assert(A::parse_i128("-170141183460469231731687303715884105728") == MIN128);
  assert(A::parse_i128("+0042") == 42 && A::parse_i128("-0") == 0);
  assert(A::parse_u128("340282366920938463463374607431768211455") == ~static_cast<unsigned __int128>(0));
  for (long long x : {0LL, 1LL, -1LL, LLONG_MIN, LLONG_MAX}) {
    __int128 y = static_cast<__int128>(x) * x * (x < 0 ? -1 : 1);
    assert(A::parse_i128(A::to_string(y)) == y);
  }
  {
    std::istringstream is("3 2\n1 2 3\n4 5 6\n-9 18446744073709551616\n");
    int h = A::read<int>(is), w = A::read<int>(is);
    (void)h;
    auto m = A::read_mat<long long>(2, static_cast<std::size_t>(w + 1), is);
    assert(m.size() == 2 && m[1][2] == 6);
    __int128 a;
    unsigned __int128 b;
    is >> a >> b;
    assert(a == -9 && b == static_cast<unsigned __int128>(1) << 64);
    std::ostringstream os;
    os << a * static_cast<__int128>(b) << ' ' << b;
    assert(os.str() == "-166020696663385964544 18446744073709551616");
    std::ostringstream o2;
    A::print_mat(m, " ", o2);
    A::print_vec(std::vector<__int128>{MIN128, 5}, ",", o2);
    A::print_vec(std::vector<int>{}, " ", o2);
    assert(o2.str() == "1 2 3\n4 5 6\n-170141183460469231731687303715884105728,5\n\n");
  }
  {  // IO-06 / IO-07（guide の例）
    std::istringstream is("1 3 5\n2 3 7\n");
    auto [U, V, W] = A::read_columns<int, int, long long>(2, is);
    A::decrement(U);
    A::decrement(V);
    assert((U == std::vector<int>{0, 1} && V == std::vector<int>{2, 2} && W == std::vector<long long>{5, 7}));
    auto v = A::read_vec<__int128>(0, is);
    assert(v.empty());
  }
  {  // IO-08
    std::ostringstream os;
    A::yes_no(true, os);
    A::yes_no(false, os);
    assert(os.str() == "Yes\nNo\n" && std::string(A::yesno(true)) == "Yes");
  }

  // INT-01 / INT-02 を愚直解と比較
  for (long long a = -30; a <= 30; a++) {
    for (long long b = -7; b <= 7; b++) {
      if (b == 0) continue;
      long long fl = 0, ce = 0;
      bool f1 = false, c1 = false;
      for (long long q = -40; q <= 40; q++) {
        if (q * b <= a && (q + 1) * b > a && b > 0) fl = q, f1 = true;
        if (q * b >= a && (q + 1) * b < a && b < 0) fl = q, f1 = true;
      }
      for (long long q = 40; q >= -40; q--) {
        if (b > 0 && q * b >= a && (q - 1) * b < a) ce = q, c1 = true;
        if (b < 0 && q * b <= a && (q - 1) * b > a) ce = q, c1 = true;
      }
      assert(f1 && c1);
      assert(A::floor_div(a, b) == fl && A::ceil_div(a, b) == ce);
      if (b > 0) {
        long long r = A::safe_mod(a, b);
        assert(0 <= r && r < b && (a - r) % b == 0);
      }
    }
  }
  assert(A::floor_div(-7, 2) == -4 && A::ceil_div(-7, 2) == -3 && A::floor_div(7, -2) == -4);
  assert(A::floor_div(LLONG_MIN, 2LL) == LLONG_MIN / 2 && A::ceil_div(LLONG_MAX, 2LL) == LLONG_MAX / 2 + 1);
  assert(A::floor_div(LLONG_MIN, LLONG_MAX) == -2 && A::ceil_div(LLONG_MIN, LLONG_MAX) == -1);
  assert(A::safe_mod(LLONG_MIN, LLONG_MAX) == LLONG_MAX - 1);
  assert(A::ceil_div(7u, 2u) == 4u && A::floor_div(7u, 2u) == 3u && A::safe_mod(7u, 5u) == 2u);
  static_assert(A::floor_div(-1, 3) == -1 && A::safe_mod(-1, 5) == 4);
  std::puts("base_io: ok");
}
