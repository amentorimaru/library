# 入出力（`io/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## io/fast_io.hpp

IO-01 高速入力 / IO-02 バッファ出力

```cpp
#include "io/fast_io.hpp"
```

- **FastInput**　`struct FastInput`<br>fread でまとめて読む高速入力
  - `explicit FastInput(std::FILE* f = stdin)`<br>ファイル f から読む入力を作る
  - `bool eof() const`<br>入力が尽きたか。O(1)
  - `std::string word()`<br>空白区切りの 1 語を読む。O(長さ)
  - `template <typename T> T read()`<br>整数（128 bit 可）・char・string・浮動小数点を 1 つ読む（尽きたら 0 か空）。O(長さ)
  - `template <typename... T> void operator()(T&... xs)`<br>in(a, b, ...) で順に読む
- **FastOutput**　`struct FastOutput`<br>バッファにためて書く高速出力（破棄時か flush で書き出す）
  - メンバ　`int precision = 15`<br>浮動小数点の小数点以下の桁数（既定 15）
  - `explicit FastOutput(std::FILE* f = stdout)`<br>ファイル f に書く出力を作る
  - `void flush()`<br>ためた内容を書き出す
  - `void put(char c)`<br>1 文字書く。O(1)
  - `template <typename T> void write(const T& x)`<br>値を 1 つ書く（整数・文字・文字列・浮動小数点）。O(長さ)
  - `template <typename... T> void operator()(const T&... xs)`<br>out(a, b, ...) で空白区切りに書いて改行する
- 変数　`FastInput fast_in`<br>stdin 用の共有入力（std::cin と混ぜない）
- 変数　`FastOutput fast_out`<br>stdout 用の共有出力（std::cout と混ぜるなら先に flush）

## io/io.hpp

IO-03 128 bit 整数の入出力 / IO-05 配列・行列の入出力 / IO-06 複数列の読み分け

```cpp
#include "io/io.hpp"
```

- `std::string to_string(unsigned __int128 x)`<br>unsigned __int128 を十進文字列にする。O(桁数)
- `std::string to_string(__int128 x)`<br>__int128 を十進文字列にする。O(桁数)
- `unsigned __int128 parse_u128(const std::string& s)`<br>十進文字列を unsigned __int128 にする（範囲外・不正は assert）。O(桁数)
- `__int128 parse_i128(const std::string& s)`<br>十進文字列を __int128 にする（範囲外・不正は assert）。O(桁数)
- `template <typename T = long long> T read(std::istream& is = std::cin)`<br>空白区切りで値を 1 つ読む（pair・tuple・128 bit 整数も可）。O(入力長)
- `template <typename T = long long> std::vector<T> read_vec(std::size_t n, std::istream& is = std::cin)`<br>n 個読んで vector で返す。O(n)
- `template <typename T = long long> std::vector<std::vector<T>> read_mat(std::size_t h, std::size_t w, std::istream& is = std::cin)`<br>h 行 w 列を読んで二重 vector で返す。O(hw)
- `template <typename T> void print_vec(const std::vector<T>& v, const std::string& sep = " ", std::ostream& os = std::cout)`<br>要素を sep 区切りで書き、最後に改行する。O(n)
- `template <typename T> void print_mat(const std::vector<std::vector<T>>& m, const std::string& sep = " ", std::ostream& os = std::cout)`<br>各行を sep 区切りで書き、行ごとに改行する。O(hw)
- `template <typename... Ts> std::tuple<std::vector<Ts>...> read_columns(std::size_t n, std::istream& is = std::cin)`<br>n 行の (t1, t2, ...) を読み、列ごとの vector の tuple で返す。O(n)
- `template <typename T> void decrement(std::vector<T>& v, T k = 1)`<br>各要素から k を引く（1 始まりを 0 始まりにする）。O(n)
- `const char* yesno(bool b)`<br>"Yes" か "No" を返す。O(1)
- `void yes_no(bool b, std::ostream& os = std::cout)`<br>"Yes" か "No" と改行を書く。O(1)
- `template <typename... Ts> void print(const Ts&... xs)`<br>空白区切りで書いて改行する（pair・tuple・vector は要素を空白区切り）
- `template <typename... Ts> void ask(const Ts&... xs)`<br>print と同じ形式で書き、すぐ flush する（対話用）
- `std::string fixed(long double x, int digits)`<br>小数点以下 digits 桁に丸めた文字列を返す
