# amentorimaru/library

**[API リファレンス](REFERENCE.md)**：ヘッダごとに include 先・名前空間・型と関数の宣言（引数つき）を並べた一覧。ヘッダから自動生成する（`python3 scripts/gen_reference.py`、古いと `check.sh` が失敗する）。各関数の説明・計算量は各ヘッダ冒頭のコメントにある。

[使い方・入出力・計算量ガイド](guide/README.md) には、問題の条件から選ぶ早見表と具体例があります。

実装担当は [第2回の実装指示書](NEXT.md) を参照。初回の [機能一覧](LIST.md) と [開発計画](PLAN.md) も参照できます。

## 検証

```sh
amentorimaru/library/scripts/check.sh
```

単独 include、二重 include と 2 翻訳単位のリンク、`test/unit` の単体・乱択テストをサニタイザ付きで実行する。CI（`.github/workflows/verify.yml`）もこのローカル検証だけを C++20 と C++23 で行う（利用者は C++20 か C++23 だけを使う）。`test/**/*.test.cpp` は外部ジャッジでの手動検証用に残してあり、`oj-verify` などで外部ジャッジにアクセスするのは利用者が明示的に行うときだけとする。

## AtCoder で使う前に

2026-12-26 確認。[AtCoder 生成AI対策ルール 20261014版](https://info.atcoder.jp/entry/llm-rules-ja) と各回の告知を優先する。ABC・ARC・AGC 開催中は Unrated 参加にも適用。AHC は別規則。過去問練習は対象外。

1. AI で作成した部分は、依存先やテンプレートを含めて **コンテスト開始前** に Web 公開する。第三者がコードと事前公開の時刻を確認できるようにする。GitHub に限定されない。ローカルコミットだけでは不可。
2. 使用する版を公開後、ログアウト状態でリンク先の内容と時刻を確認する。開始前に公開版を固定しておくと照合しやすい。
3. 提出コードに参照 URL を残す。他人が AI で作ったコードにも適用される。事前公開済みのリポジトリへのリンク一つで足り、AI 使用の明記は不要。外部ライブラリの出典とライセンスは別途確認する。
4. 開催中は生成 AI 補完を切り、AI に実装、レビュー、バグ診断などを依頼しない。翻訳の例外は公式条件を確認する。難読化は禁止。バイナリ埋め込みには元コードの確認手段が必要。

## 出典を残す方法

親の procon から以下のように使う。

```cpp
#include "amentorimaru/library/cpp/include/other/timer.hpp"
```

- 各ヘッダの `#pragma once` 直後にファイル URL 付きの BEGIN、末尾に END コメントを置く。新規ヘッダも同様にする。直接 `oj-bundle` を使う場合もコメントと `#line` が残る。main のリンクは更新で内容が変わる。
- `tools/pc bundle --print` と `tools/pc submit` は展開された自作ヘッダ一覧と出典を先頭にも付ける。変更がある場合は警告し、リポジトリ URL を使う。警告がなくてもローカル HEAD の push・公開時刻は判定できない。提出前に必ず確認する。
- 手で貼った断片は自動検出できない。次のコマンドで **コミット済み** のファイルから両端を含む行範囲を出力し、前後のコメントごと貼る。既定は HEAD。公開済みの版を指定するには `--ref コミットID` を加える。行番号は指定した版で数える。必要な include や名前空間は別途用意する。

```sh
python3 amentorimaru/library/scripts/excerpt.py other/timer.hpp 3 23 --ref c28570dad6fe67223519a21f083e66715854657d
```

他のリポジトリや解答本体の AI 生成部分はこの URL でカバーされない。
