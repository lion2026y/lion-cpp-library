# value_init

[Source](../src/utils/value_init.hpp)

## 概要

値初期化した `T{}`（`int` なら `0`、`string` なら空文字列）を返す関数テンプレート。

単位元や初期値を「値を返す関数」として受け取るライブラリのデフォルト引数として使う（例: [RedBlackTree](RedBlackTree.md) や [interval_set](interval_set.md) の `f_e`）。値ではなく関数を渡すので、`string` のようにテンプレート引数（NTTP）にできない型の値も指定できる。

デフォルト引数に `[] { return T{}; }` のようなラムダを直接書かないこと。デフォルト引数が使われるたびに別の型になるので、同じ `S<int>` どうしでも代入や参照渡しができなくなる。

## テンプレートパラメータ

| パラメータ | デフォルト | 説明 |
|---|---|---|
| `T` | — | 返す値の型。`T{}` で構築できること |

## 定義

```cpp
template<class T>
constexpr T value_init() { return T{}; }
```

**計算量**

- `T{}` の構築 1 回分

**使用例**

```cpp
value_init<int>();    // 0
value_init<string>(); // ""

template<class T, auto f_e = value_init<T>> struct S { T x = f_e(); };
S<int> s; // s.x == 0
S<int, [] { return -1; }> t; // t.x == -1
```
