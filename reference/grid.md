# グリッド（`grid/`）

[目次に戻る](README.md)

- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。
- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。
- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。

## grid/grid.hpp

GRID-01 座標型と方向ベクトル / GRID-02 4・8 近傍列挙 / GRID-03 番兵付きグリッド / GRID-08 グリッド BFS

```cpp
#include "grid/grid.hpp"
```

- **Point**　`struct Point`<br>マスの座標（行 r, 列 c）。方向は DIR4（右・下・左・上）と DIR8（右から時計回り）
  - 非メンバ　`Point operator+(Point a, Point b)`<br>座標の和・差・比較 + − += == != <。O(1)
- `int dir_index(char ch)`<br>方向文字 'R' / 'D' / 'L' / 'U' の DIR4 の添字を返す。O(1)
- `bool in_grid(Point p, int h, int w)`<br>p が h × w の盤内か。O(1)
- `template <typename F> void for_each_neighbor(Point p, int h, int w, F f, bool eight = false)`<br>盤内の近傍（4 か 8）ごとに f(Point) を呼ぶ。O(1)
- `std::vector<Point> neighbors(Point p, int h, int w, bool eight = false)`<br>盤内の近傍を返す。O(1)
- `std::vector<std::string> add_border(const std::vector<std::string>& g, char wall)`<br>外周を wall で埋めた (h+2) × (w+2) の盤面を返す。O(HW)
- `template <typename T> std::vector<std::vector<T>> add_border(const std::vector<std::vector<T>>& g, const T& wall)`<br>外周を wall で埋めた (h+2) × (w+2) の盤面を返す。O(HW)
- `template <typename F> std::vector<std::vector<int>> grid_bfs(int h, int w, F passable, const std::vector<Point>& starts)`<br>passable なマスを上下左右に進む多始点最短手数を返す（到達不能は −1）。O(HW)
- `std::vector<std::vector<int>> grid_bfs(const std::vector<std::string>& g, const std::vector<Point>& starts, char wall = '#')`<br>wall 以外のマスを上下左右に進む多始点最短手数を返す（到達不能は −1）。O(HW)
- `template <typename Row> std::vector<Row> transpose(const std::vector<Row>& g)`<br>転置を返す。O(HW)
- `template <typename Row> std::vector<Row> flip_lr(std::vector<Row> g)`<br>左右反転を返す。O(HW)
- `template <typename Row> std::vector<Row> flip_ud(std::vector<Row> g)`<br>上下反転を返す。O(HW)
- `template <typename Row> std::vector<Row> rotate_cw(const std::vector<Row>& g)`<br>時計回りに 90° 回転した盤面を返す。O(HW)
- `template <typename Row> std::vector<Row> rotate_ccw(const std::vector<Row>& g)`<br>反時計回りに 90° 回転した盤面を返す。O(HW)
- `template <typename Row> std::vector<Row> subgrid(const std::vector<Row>& g, int r0, int c0, int r1, int c1)`<br>[r0, r1) × [c0, c1) を切り出す。O(面積)
- `std::vector<Point> normalize(std::vector<Point> pts)`<br>最小の行・列が 0 になるよう平行移動して昇順に並べる。O(n log n)
- **Labels**　`struct Labels`<br>連結領域のラベル（成分数 count、各マスの成分番号 label、通れないマスは −1）
- `template <typename F> Labels label_components(int h, int w, F passable, bool eight = false)`<br>passable なマスの連結成分にラベルを付ける。O(HW)
- **CompressedPoints**　`struct CompressedPoints`<br>二次元座標圧縮（各軸の座標 rows・cols と各点の順位 r・c）
  - `explicit CompressedPoints(const std::vector<Point>& pts)`<br>点の列から作る。O(n log n)
- **Dice**　`template <typename T = int> struct Dice`<br>サイコロ（top・bottom・front・back・right・left の 6 面）
  - `void roll(int k)`<br>DIR4[k] の方向へ 1 マス転がす。O(1)
  - `void turn_cw()`<br>上から見て時計回りに回す。O(1)
  - 非メンバ　`bool operator==(const Dice& a, const Dice& b)`<br>6 面が等しいか。O(1)
