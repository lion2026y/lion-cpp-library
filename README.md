# cpp_library

競技プログラミング向けC++ライブラリ。

## ディレクトリ構成

```
cpp_library/
├── src/          # ライブラリのソース（ジャンル別）
├── lion/         # インクルード用まとめファイル
├── document/     # 各ライブラリのドキュメント
└── test/         # ライブラリのテスト
```

## インクルード方法

全ライブラリ一括インクルード:

```cpp
#include "lion/all.hpp"
```

個別インクルード:

```cpp
#include "lion/hashmap.hpp"
#include "lion/memory_pool.hpp"
// ...
```

## 名前空間

定義はすべて `namespace lion` に入っている（マクロと、`std::hash` の特殊化を除く）。`using namespace lion;` を書くか、`lion::point<long long>` のように修飾して使う。

```cpp
#include "lion/point.hpp"
using namespace std;
using namespace lion;

point<long long> p(1, 2);
```

各ドキュメントの説明とコード例は、`using namespace std;` と `using namespace lion;` を書いた前提で `lion::` を省略している。

## ライブラリ一覧

### algebra

代数的構造・数値型・整数論ライブラリ。

- [fraction.hpp](src/algebra/fraction.hpp) \
  有理数（分数）構造体 `frac`。常に既約・分母正の正規形で保持し、四則演算・比較・入出力をサポート。整数との混在演算も可能。 \
  [document](document/fraction.md)
- [sieve.hpp](src/algebra/sieve.hpp) \
  エラトステネスの篩による最小素因数テーブルと素数リスト。素数判定・素因数分解・約数列挙を提供し、テーブルサイズ $n$ に対し $n^2$ 未満の値まで扱える。 \
  [document](document/sieve.md)

### geometry

2次元幾何演算ライブラリ。

- [line_segment.hpp](src/geometry/line_segment.hpp) \
  点と線分の距離計算など、2次元線分演算を提供する構造体。`point` に依存する。 \
  [document](document/line_segment.md)
- [point.hpp](src/geometry/point.hpp) \
  2次元座標・ベクトル構造体。距離・内積・外積・偏角などの幾何演算に加え、点によるグリッド添字アクセス（`at`/`at_safe`）を提供する。 \
  [document](document/point.md)

### graph

グラフの入力・構築などグラフ関連のライブラリ。

- [adjacency_list.hpp](src/graph/adjacency_list.hpp) \
  標準入力から辺を読み込み、0-indexed の隣接リストを返す関数群。有向/無向・1-indexed/0-indexed・重みの有無・木（$n - 1$ 辺）を引数やオーバーロードで切り替えられ、範囲外の頂点番号は `assert` で検出する。 \
  [document](document/adjacency_list.md)

### grid

多次元配列・グリッド操作ユーティリティ。

- [cumulative_sum.hpp](src/grid/cumulative_sum.hpp) \
  任意の $d$ 次元配列の累積和をその場で計算するテンプレート関数。二項演算を差し替え可能（default 加算）で、次元数は自動判定する。 \
  [document](document/cumulative_sum.md)
- [grid_transform.hpp](src/grid/grid_transform.hpp) \
  2次元 `random_access_range` の転置・90度回転を行うテンプレート関数。非矩形入力は assert で検出する。 \
  [document](document/grid_transform.md)

### hashmap

ハッシュマップ。

- [hashmap.hpp](src/hashmap/hashmap.hpp) \
  Swissテーブルをベースとした高速ハッシュマップ (`swiss_table`)。カスタムハッシュ・イコール・デフォルト値を指定可能。

### pool

動的メモリ確保のコストを抑えるメモリ管理ユーティリティ。

- [memory_pool.hpp](src/pool/memory_pool.hpp) \
  メモリプール。`malloc` によるチャンク確保とフリーリストを組み合わせ、`alloc`/`free` を均し $O(1)$ で提供する。
- [static_pool.hpp](src/pool/static_pool.hpp) \
  静的配列による index 版メモリプール。`alloc` が返すハンドル（`id_type`）で要素にアクセスし、確保済み要素は移動しない。グローバル/`new` 確保前提。`LION_DEBUG` の有無で下記 2 つの実体を切り替えるので、利用側はこのファイルだけを include し、ハンドルは `id_type` で受ける。 \
  [document](document/static_pool.md)
  - [static_pool_checked.hpp](src/pool/static_pool_checked.hpp) \
    `static_pool` の `LION_DEBUG` 定義時の実体（誤用検知版）。世代付きハンドルにより、free 後アクセス・二重 free・再確保後の古いハンドルの使用・解放済み領域への書き込み・容量超過などを `assert` で検出する（速度は不問）。 \
    [document](document/static_pool_checked.md)
  - [static_pool_fast.hpp](src/pool/static_pool_fast.hpp) \
    `static_pool` の通常ビルドでの実体。intrusive free list により `alloc`/`free`/`clear` が $O(1)$。誤用は検知しない。 \
    [document](document/static_pool_fast.md)

### others

その他のデータ構造・ユーティリティ。

- [binary_search.hpp](src/others/binary_search.hpp) \
  整数の範囲で単調な述語の境界を求める二分探索。`ok < ng` でも `ok > ng` でもよく、幅を符号なしで計算するので型の最小値・最大値や unsigned 型でもオーバーフローしない。`ok` の更新は分岐なし（cmov）で、安い述語でも分岐予測ミスで遅くならない。`std::binary_search` と同名だが、述語を渡す呼び出しは常にこちらに解決される。 \
  [document](document/binary_search.md)
- [divset.hpp](src/others/divset.hpp) \
  多重集合を比較関数の意味で大きいもの $k$ 個とそれ以外に分けて保持する構造体。要素の出入り時のコールバック `add`/`del` で上位 $k$ 個の和などを差分管理でき、追加・削除・$k$ の増減を $O(\log n)$ でサポート。`noop` に依存する。 \
  [document](document/divset.md)
- [interval_set.hpp](src/others/interval_set.hpp) \
  互いに交わらない半開区間 $[l, r)$ と値の組を `std::set` で管理する構造体。区間代入・区間削除・点を含む区間の検索・mex をサポートし、接する同じ値の区間は自動で連結される。区間の出入り時のコールバック `add`/`del` で集計値を差分管理でき、各操作は償却 $O(\log n)$。`noop` と `value_init` に依存する。 \
  [document](document/interval_set.md)
- [timer.hpp](src/others/timer.hpp) \
  経過時間をミリ秒単位で計測するタイマー。`steady_clock` ベースで単調増加保証。インスタンス `cl` が `namespace lion` に定義済み。 \
  [document](document/timer.md)

### self_balancing_BST

平衡二分探索木。区間演算等をサポートする。

- [lazy_RedBlackTree.hpp](src/self_balancing_BST/lazy_RedBlackTree.hpp) \
  遅延伝播対応の平衡二分探索木（赤黒木）。区間への作用・区間積クエリ・分割合併を $O(\log N)$ でサポート。`memory_pool` と `value_init` に依存する。
- [RedBlackTree.hpp](src/self_balancing_BST/RedBlackTree.hpp) \
  キーと値のペアを管理する平衡二分探索木（赤黒木）。挿入・削除・検索・区間積クエリ・二分探索・木の分割合併を $O(\log N)$ でサポート。 \
  [document](document/RedBlackTree.md)
- [WeightBalancedLeafyTree.hpp](src/self_balancing_BST/WeightBalancedLeafyTree.hpp) \
  重み平衡 leafy 木。key 型を `void` にすると列（index 指定の挿入・削除・区間積・分割・連結）、key 型を指定すると key が一意の順序付き map（key 範囲・index 範囲の区間積、木上二分探索、分割、併合）として使える。各操作 $O(\log N)$。`static_pool` と `value_init` に依存する。 \
  [document](document/WeightBalancedLeafyTree.md)

### utils

小さな汎用部品。他のライブラリから共通で使うこともある短い関数。

- [arithmetic_sum.hpp](src/utils/arithmetic_sum.hpp) \
  連続する整数の和 `tri(x)` $= x(x+1)/2$、`nc2(x)` $= x(x-1)/2$、`range_sum(l, r)` $= (l+r-1)(r-l)/2$。偶数の因数を先に 2 で割るので結果が収まれば基本溢れず、`int` を渡しても `long long` で計算する。`tri<mint>(x)` のように戻り値の型も指定できる。 \
  [document](document/arithmetic_sum.md)
- [noop.hpp](src/utils/noop.hpp) \
  任意の引数を受け取って何もしない関数オブジェクト `noop`。コールバックを受け取るライブラリのデフォルト引数（NTTP）として使う。 \
  [document](document/noop.md)
- [value_init.hpp](src/utils/value_init.hpp) \
  値初期化した `T{}` を返す関数テンプレート `value_init<T>`。単位元や初期値を返す関数を受け取るライブラリのデフォルト引数（NTTP）として使う。 \
  [document](document/value_init.md)
