# arithmetic_sum

[Source](../src/utils/arithmetic_sum.hpp)

## 概要

連続する整数の和を返す 3 つの関数。

- `tri(x)` $= 1 + 2 + \dots + x = \dfrac{x(x+1)}{2}$（三角数）
- `nc2(x)` $= 0 + 1 + \dots + (x-1) = \dfrac{x(x-1)}{2} = \dbinom{x}{2}$
- `range_sum(l, r)` $= l + (l+1) + \dots + (r-1) = \dfrac{(l+r-1)(r-l)}{2}$（半開区間 $[l, r)$ の整数の和）

長さ $c$ の列に含まれる区間の個数（`tri(c)`）、$t$ 個から 2 個選ぶペアの個数（`nc2(t)`）、区間内の整数の和（`range_sum(l, r)`）などに使う。

**注意点**

- 2 つの因数のうち偶数のほう（必ずちょうど一方が偶数）を先に 2 で割ってから掛ける。$(l+r-1)(r-l)$ のような積を作らないので、結果が戻り値の型に収まれば基本的にはオーバーフローしない。たとえば `long long` の `tri(x)` は $x \leq 4294967295$ まで正しい（`x * (x + 1) / 2` と書くと $x \geq 3037000500$ で溢れる）。
- 引数は符号付きの共通の型 $Z$ = `make_signed_t<common_type_t<引数の型..., long long>>` に変換して計算する。ふつうは `long long` で、`int` を渡しても `long long` で計算するので、`int c` に対する `c * (c + 1) / 2` のような溢れは起きない。`size_t` などの符号なし型を渡しても符号付きで計算し、符号付きで返す。
- 戻り値の型はテンプレート引数 `R` で指定できる（省略すると $Z$）。`R` に modint を指定すると、2 で割った後の因数を `R` に変換してから掛けるので、結果が `long long` に収まらなくても mod での値が求まる。2 の逆元は使わないので、法が偶数でもよい。`__int128` を指定すると、結果が `long long` に収まらなくても正確な値が求まる。
- どんな整数を渡しても式どおりの値を返す。`range_sum(l, r)` は $r < l$ なら $-(r + (r+1) + \dots + (l-1))$ を返し、`tri(x)`, `nc2(x)` は $x < 0$ でも $\dfrac{x(x+1)}{2}$, $\dfrac{x(x-1)}{2}$ を返す。
- GNU 拡張なしの `-std=c++23` では、`__int128` を引数には渡せない（`integral` を満たさないため。`-std=gnu++23` なら渡せる）。戻り値の型 `R` にはどちらでも指定できる。

## テンプレートパラメータ

| パラメータ | デフォルト | 説明 |
|---|---|---|
| `R` | `void` | 戻り値の型。`void` なら $Z$ で返す。$Z$ の値から `R(z)` で構築でき、`R` 同士の `*` が定義されていること（modint, `__int128`, `double` など）。正確には `R` 同士の積の型で返る |
| `I`, `J` | — | 引数の型。引数から推論される。`integral` を満たすこと |

## 関数

### tri

```cpp
template<class R = void, integral I>
auto tri(I x)
```

$1 + 2 + \dots + x = \dfrac{x(x+1)}{2}$ を返す。`range_sum<R>(1, x + 1)` と同じ。

**制約**

- $x + 1$ が $Z$ に収まること
- 結果が戻り値の型に収まること（`long long` なら $-4294967296 \leq x \leq 4294967295$。modint なら不要）

**計算量**

- $O(1)$

**使用例**

```cpp
tri(10); // 55
tri(0);  // 0
// 長さ c の列に含まれる (空でない) 区間の個数
int c = 100000;
long long k = tri(c); // 5000050000 (int を渡しても long long で計算する)
// 1 + 2 + ... + 10^18 (mod 998244353)
mint m = tri<mint>(1000000000000000000LL);
```

---

### nc2

```cpp
template<class R = void, integral I>
auto nc2(I x)
```

$0 + 1 + \dots + (x-1) = \dfrac{x(x-1)}{2} = \dbinom{x}{2}$（$x$ 個から 2 個選ぶ組合せの数）を返す。`range_sum<R>(0, x)` と同じ。

**制約**

- $x - 1$ が $Z$ に収まること
- 結果が戻り値の型に収まること（`long long` なら $-4294967295 \leq x \leq 4294967296$。modint なら不要）

**計算量**

- $O(1)$

**使用例**

```cpp
nc2(5); // 10
nc2(1); // 0
// 同じ値どうしのペアの個数
map<int, long long> cnt = {{1, 3}, {2, 4}};
long long pairs = 0;
for(auto [v, t]: cnt) pairs += nc2(t); // 3 + 6 = 9
```

---

### range_sum

```cpp
template<class R = void, integral I, integral J>
auto range_sum(I l, J r)
```

$l + (l+1) + \dots + (r-1) = \dfrac{(l+r-1)(r-l)}{2}$ を返す。$l = r$ なら $0$、$r < l$ なら $-(r + (r+1) + \dots + (l-1))$ を返す。

**制約**

- $l + r - 1$, $r - l$ が $Z$ に収まること（`long long` なら $|l|, |r| < 2^{62} \approx 4.6 \times 10^{18}$ で必ず収まる）
- 結果が戻り値の型に収まること（modint なら不要）

**計算量**

- $O(1)$

**使用例**

```cpp
range_sum(3, 7);  // 3 + 4 + 5 + 6 = 18
range_sum(5, 5);  // 0
range_sum(7, 3);  // -(3 + 4 + 5 + 6) = -18
range_sum(-2, 3); // -2 + -1 + 0 + 1 + 2 = 0
// 10^17 + ... + (10^18 - 1) (mod 998244353)
mint s = range_sum<mint>(100000000000000000LL, 1000000000000000000LL);
```
