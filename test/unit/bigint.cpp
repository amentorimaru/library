// 1 行に "op a b" を読み、結果を出力する。bigint.py が Python の整数と照合する。
#undef NDEBUG
#include "../../cpp/include/math/bigint.hpp"

#include <cassert>
#include <climits>
#include <iostream>
#include <sstream>
#include <string>

using amentorimaru::BigInt;

static void fixed_cases() {
  assert(BigInt("999999999999999999999999999999") + BigInt(1) == BigInt("1000000000000000000000000000000"));
  assert((BigInt("999999999999999999999999999999") + BigInt(1)).to_string() == "1000000000000000000000000000000");
  assert(BigInt("-0").to_string() == "0" && BigInt("+000").to_string() == "0" && BigInt("-0007").to_string() == "-7");
  assert(BigInt(LLONG_MIN).to_string() == "-9223372036854775808");
  assert(BigInt(LLONG_MAX).to_string() == "9223372036854775807");
  assert((BigInt(-7) / BigInt(3)).to_string() == "-2" && (BigInt(-7) % BigInt(3)).to_string() == "-1");
  assert((BigInt(7) / BigInt(-3)).to_string() == "-2" && (BigInt(7) % BigInt(-3)).to_string() == "1");
  assert(-BigInt(0) == BigInt(0) && (BigInt(5) - BigInt(5)).sign() == 0);
  BigInt a("123456789012345678901234567890");
  BigInt b = a;
  b += b;
  assert(b == a * BigInt(2));
  b = a;
  b -= b;
  assert(b.is_zero());
  b = a;
  b *= b;
  assert(b == a * a);
  b = a;
  b /= b;
  assert(b == BigInt(1));
  b = a;
  b %= b;
  assert(b.is_zero());
  std::istringstream is("  -00123 456");
  BigInt x, y;
  is >> x >> y;
  std::ostringstream os;
  os << x << ' ' << y;
  assert(os.str() == "-123 456");
  assert(BigInt(-5) < BigInt(3) && BigInt(-5) < BigInt(-3) && BigInt(10) > 9 && BigInt(-1) <= -1);
}

int main() {
  fixed_cases();
  std::ios::sync_with_stdio(false);
  std::string op, sa, sb;
  while (std::cin >> op >> sa >> sb) {
    BigInt a(sa), b(sb);
    if (op == "+") std::cout << a + b << '\n';
    else if (op == "-") std::cout << a - b << '\n';
    else if (op == "*") std::cout << a * b << '\n';
    else if (op == "/") std::cout << a / b << '\n';
    else if (op == "%") std::cout << a % b << '\n';
    else if (op == "cmp") std::cout << compare(a, b) << ' ' << (a == b) << (a < b) << (a <= b) << (a > b) << (a >= b) << (a != b) << '\n';
    else if (op == "neg") std::cout << -a << '\n';
    else if (op == "rt") std::cout << a << '\n';
  }
}
