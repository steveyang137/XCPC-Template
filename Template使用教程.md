# Template 使用教程

## 取用板子

1. 在 `code/` 找到对应算法，先读文件开头的用途、下标和容量约定。
2. 完整程序统一放 `#include<bits/stdc++.h>` 和 `using namespace std;`。板子的普通有符号
   整数用 `int`，默认在头文件之后、板子之前写 `#define int long long`，入口用 `signed main()`。
   使用 PBDS 时在这里加入对应的 GNU 头文件。用到 `__int128` 的片段需要编译器支持该扩展。
3. 在板子之前声明它需要的 `N`、`M`、`INF` 或 `MODP`。数组容量包含哨兵及边界。
   多个片段各有自己的命名约定，放入同一题时按实际冲突调整。
4. 对象含定长大数组时放在全局。每组测试按接口执行 `init` 或 `build`，并重置边表、
   根编号和调用方持有的状态。

## 整数二分

区间边界用 `l,r`，中点用 `mid=(((r-l)>>1)+l)`。对于下标从 1 开始的有序数组，
设哨兵 `l=0,r=n+1`，在 `r-l>1` 时继续二分。找第一个 `>=x` 的位置取 `r`，
找最后一个 `<=x` 的位置取 `l`。

## 线段树

线段树类名为 `SegTree`，全局实例为 `sgt`。普通线段树用 `sgt.build(n,a)`
建树，之后可直接传目标区间或单点位置。内部递归从根编号 1 开始，`p` 是当前节点，
`[pl,pr]` 是节点区间，`[l,r]` 是目标区间，单点修改用 `k,d` 表示位置和值。

固定区间树使用 `struct Node { ... } tr[N<<2]`。宏 `mid` 展开为
`(((pr-pl)>>1)+pl)`，`ls` 和 `rs` 展开为 `(p<<1)` 和 `(p<<1|1)`。
在类定义结束后用 `#undef` 撤销三个宏。

- 完整覆盖时直接更新节点和懒标记。部分覆盖时先 `pushdown`，递归修改后再 `pushup`。
- `pushup` 和 `pushdown` 只收 `p`，需要区间长度时收 `p,pl,pr`。
- 部分覆盖查询先 `pushdown`，随后按从左到右的顺序合并结果。最大子段和等信息的合并顺序有意义。
- 区间加与赋值板子的 `add` 做加法，`modify` 做赋值，`query` 求和。赋值覆盖旧标记，
  后续加法累入未下传的赋值值，赋值为 0 也有效。
- 区间合并板子用 `sgt.modify(k,d)` 单点赋值，通过 `sgt.query(l,r).ans`
  取最大非空子段和。整段加法会改变最优子段的长度，仅凭 `sum,pre,suf,ans` 无法更新。
- 动态开点、权值线段树合并与分裂、主席树用 `tr[M]` 节点池和 `son` 数组存孩子编号。
  按操作数和每次新增节点数估算 `M`，预留 0 号空节点。主席树新增版本只复制访问路径。

下面演示区间加、赋值和求和。将示例保存为 `tests/check-seg.cpp` 时，`#include` 路径
相对于该文件。

~~~cpp
#include<bits/stdc++.h>
using namespace std;

#define int long long
const int N=200005;
#include "../code/03-数据结构/07-线段树区间加与赋值.hpp"

int a[N];

signed main() {
    int n=3;
    a[1]=1,a[2]=2,a[3]=3;
    sgt.build(n,a);
    sgt.add(1,2,4);
    if(sgt.query(1,3)!=14) return 1;
    sgt.modify(2,3,0);
    return sgt.query(1,3)!=5;
}
~~~

从项目根目录运行。

~~~bash
mkdir -p tests/bin
g++ -std=c++17 -O2 tests/check-seg.cpp -o tests/bin/check-seg
tests/bin/check-seg
~~~

## 图论、树论和字符串接口

- 带权图的邻接项按 `{to,w}` 存，带边号的无向图按 `{to,id}` 存。同一条无向边两端使用
  同一个 `id`。Dijkstra 调用 `dij(n,s)`，结果读 `dis`。
- 树链剖分先填 `hld.g` 再调用 `hld.init(root)`。`hld.solve(u,v,f)` 把路径拆成
  编号区间传给 `f`。子树区间从 `hld.dfn[p]` 开始，长度为 `hld.siz[p]`。
- `KMP(s,t)` 返回模式串 `t` 在文本串 `s` 中的 0-based 起点。
  AC 自动机先 `ac.init()`，再保存每次 `ac.insert(t)` 返回的节点，全部插入后调用
  `ac.build()`。`ac.query(s)` 之后从 `ac.cnt` 读取这些节点对应的出现次数。

## 验证与生成 PDF

通常先用小数据枚举，再用 `code/01-基础算法/` 内的对拍和随机数据脚本比较板子与朴素实现。
分配容量前估算数组字节数，注意 `#define int long long` 会增大下标、邻接表和节点的内存。
图论板子额外检查重边、自环、孤立点和不可达点。多测时连跑两组规模不同的数据，检查清空逻辑。

算法验证通过后，运行 `make pdf` 更新 Notebook，或用 `make watch` 在保存文件时自动更新。
