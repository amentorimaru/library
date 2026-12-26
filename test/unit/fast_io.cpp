// IO-01・IO-02：一時ファイル経由で読み書きを確かめる
#undef NDEBUG
#include "../../cpp/include/io/fast_io.hpp"

#include <cassert>
#include <climits>
#include <cstdio>
#include <string>

namespace A = amentorimaru;

int main() {
  std::FILE* f = std::tmpfile();
  std::fputs("  -9223372036854775808 18446744073709551615\n x hello\t-170141183460469231731687303715884105728 2.5 -1e3\n7", f);
  std::rewind(f);
  A::FastInput in(f);
  long long a;
  unsigned long long b;
  char c;
  std::string s;
  __int128 d;
  double e;
  long double g;
  in(a, b, c, s, d, e, g);
  assert(a == LLONG_MIN && b == ULLONG_MAX && c == 'x' && s == "hello" && e == 2.5 && g == -1000);
  assert(d == static_cast<__int128>(static_cast<unsigned __int128>(1) << 127));
  assert(in.read<int>() == 7 && !in.eof());
  assert(in.read<int>() == 0 && in.eof());
  std::fclose(f);

  std::FILE* o = std::tmpfile();
  {
    A::FastOutput out(o);
    out(LLONG_MIN, ULLONG_MAX, 'c', std::string("str"), "lit", d, true);
    out.precision = 3;
    out(3.14159, -0.0005);
    for (int i = 0; i < 100000; i++) out.write(i % 10);  // バッファを何度もあふれさせる
    out.put('\n');
  }
  std::rewind(o);
  std::string all;
  char buf[4096];
  std::size_t n;
  while ((n = std::fread(buf, 1, sizeof(buf), o)) > 0) all.append(buf, n);
  std::string head = "-9223372036854775808 18446744073709551615 c str lit -170141183460469231731687303715884105728 1\n3.142 -0.001\n";
  assert(all.substr(0, head.size()) == head);
  assert(all.size() == head.size() + 100001 && all[head.size() + 12345] == '5');
  std::fclose(o);
  std::puts("fast_io: ok");
}
