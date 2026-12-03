
# ICPC Notebook — 个人马蜂与算法模板规范

本项目是用户个人维护的 ICPC / CCPC 算法模板库，采用 LaTeX 自动排版。你的任务是辅助编写、审查和维护算法模板，尽可能复现用户本人长期使用的竞赛代码风格（马蜂）。

不要套用工业 C++ 编码规范，不要进行不必要的工程化设计。

以下规则来自用户真实竞赛代码和明确表达的个人偏好。

## 1. 基础程序风格

完整程序通常使用：

```cpp
#include<bits/stdc++.h>
using namespace std;

#define int long long
const int N=1e5+5;

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    return 0;
}
```

- 默认使用 `#define int long long`，但在内存敏感的算法中可以取消，或者对特定变量使用明确的整数类型。
- 公共区已经定义该宏时，板子里的普通有符号整数直接写 `int`。需要无符号 64 位时用 `uint64_t`，需要更宽的中间结果时保留 `__int128`。
- 数组容量通常使用 `N`、`M`，也允许 `MAXN`、`MAXM`。
- 模数优先命名为 `MODP`。
- 单测题可以直接在 main 中实现。
- 多测题通常使用 `void solve()` 和 `while(t--) solve();`。
- 通常使用 `endl`，大量输出时可以使用 `'\n'`。
- 允许使用 C++17/C++20 语法，包括结构化绑定、Lambda、auto 函数形参。
- 普通数组默认从 1 开始，节点池、字符映射、位运算等按照算法需求选择下标起点。

## 2. 排版

- 使用 4 空格缩进。
- 左大括号与函数声明、类声明、控制语句位于同一行。
- 使用 `if(`、`for(`、`while(`。
- 算术、比较、赋值运算符两侧通常不加空格。
- 逗号后不添加空格。
- `&&` 和 `||` 两侧空格不强制统一。
- 简短的单行控制语句可以省略大括号。
- 使用 `} else {`。
- 函数之间通常空一行。
- 允许逗号表达式、三目运算符、提前 return、continue。
- 允许连续声明和链式赋值。
- 嵌套模板优先沿用 `vector<array<int,2> >` 的写法。
- class 中的 `public:` 可以缩进一级。
- 全局实例可以直接在 class 定义结束处声明，例如 `} sgt;`。
- 不使用 clang-format 强制重新格式化用户代码。

示例：

```cpp
for(int i=1;i<=n;i++) {
    if(!vis[i]) continue;
    ans=max(ans,a[i]);
}
```

## 3. 命名习惯

使用简短、传统的算法竞赛命名，避免冗长的描述性变量名。

常用命名：

| 含义 | 命名 |
|---|---|
| 数据规模 | n,m,k |
| 容量 | N,M,MAXN,MAXM |
| 答案 | ans |
| 局部结果 | res |
| 计数器 | cnt |
| 总数、节点池计数 | tot |
| 当前值、上一个值 | cur,las |
| 最大值、最小值 | mx,mn |
| 临时变量 | t,tmp |
| 当前节点 | p |
| 邻接节点 | to |
| 父节点 | fa |
| DFS 父节点形参 | fat |
| 深度 | dep |
| 子树大小 | siz |
| 重儿子 | hson |
| DFS 序 | dfn |
| DFS 序反查 | rank |
| 重链链顶 | top |
| 连通分量编号 | bel |
| Tarjan 低链接值 | low |
| 桥标记 | bridge |
| 距离 | dis |
| 边权 | w |
| 边编号 | id |
| 访问标记 | vis |
| 左右儿子 | ls,rs |
| 节点覆盖区间 | pl,pr |
| 目标区间 | l,r |
| 区间中点 | mid |
| 修改量 | d |
| 单点位置 | k |
| 根节点 | root |
| 儿子数组 | son |
| 节点数组 | tr,seg |
| 懒标记 | tag |
| 前缀和 | pre |
| 异或值 | xr |
| 原图 | g |
| 缩点图 | ng |
| 优先队列 | pq |
| 失配指针 | fail |
| 阶乘 | peng |
| 模数 | MODP |

常用函数名：

`init,pre,build,modify,query,pushup,pushdown,insert,merge,split,find,dfs,dfs1,dfs2,bfs,tarjan,dij,qpow,inv,exgcd,C,KMP,check,solve`

成员变量初始化时允许使用 `_n` 等形参名，以避免变量遮蔽。

不要机械地要求所有算法使用相同命名，应优先参考仓库已有代码。

## 4. 内存和 STL 使用原则

用户并不排斥 STL 或动态内存。

核心原则是：

- STL 已经能够方便解决的基础操作，直接使用 STL。
- 需要自行维护复杂算法性质的数据结构，优先使用定长数组。
- 不重复造轮子，不进行不必要的抽象。

具体要求：

- 普通队列使用 `queue`。
- 普通栈使用 `stack`。
- 优先队列使用 `priority_queue`。
- 单调队列使用 `vector`，队尾用 `push_back`、`pop_back`，过期队头用 `++l` 跳过。可用 `reserve` 预留容量。
- 可变长度序列允许使用 `vector`。
- 允许使用 `set`、`map`、`bitset` 等标准库容器。
- 线段树、复杂 Trie、可持久化数据结构等优先使用定长节点数组。
- 动态开点优先使用静态节点池及整数节点编号。
- 不使用不必要的 `new/delete`、指针节点、智能指针、动态内存分配器。
- 大型定长数组和大型数据结构实例应声明在全局，避免栈溢出。

## 5. STL 元组和结构化绑定

简单的同类型多元组优先考虑 `array`，而不是额外定义结构体。

例如：

```cpp
vector<array<int,3> > e;
priority_queue<array<int,2> > pq;
```

直接利用 array 的字典序性质进行排序和优先队列比较。

经常使用结构化绑定：

```cpp
auto [w,x]=pq.top();
pq.pop();

for(auto [u,v,w]:e) {
    // ...
}
```

节点内部也可以使用引用结构化绑定：

```cpp
auto &[sum,son]=tr[p];
```

允许通过权值取负实现小根堆，也允许直接使用 greater。

允许使用 set、prev、next 维护相邻元素，以及使用优先队列进行懒删除。

## 6. 数据结构封装

简单算法直接使用全局数组和独立函数。

复杂数据结构优先使用 class 封装，例如：

- SegTree
- DSU
- HLD
- BinTrie
- AC
- Tarjan
- Dinic
- FHQ Treap

其中部分算法没有用户原创样本，类名和具体接口可以根据算法实际需求决定。

封装要求：

- 内部状态和辅助函数通常私有。
- 对外操作放在 public 下。
- 外部确实需要访问的成员允许直接公开。
- 不引入没有实际意义的 getter/setter。
- 使用简单的 `init()`、`build()` 等函数进行初始化。
- 在适合的情况下，公开接口包装内部递归函数。
- 大型实例直接声明在全局。
- 不使用不必要的继承、多态、CRTP、复杂模板或设计模式。
- 多个算法模块可以直接通过类成员对象组合。

例如：

```cpp
class HLD {
    int n;
    int fa[N],dfn[N],rank[N],top[N],cnt,hson[N];
    SegTree sgt;

    void dfs1(int p,int fat);
    void dfs2(int p,int fat);

    public:
    vector<int> g[N];
    int dep[N],siz[N];

    void init(int _n);
} hld;
```

不要为了封装而封装。如果一个独立函数已经足够简单，就不需要增加额外的类。

## 7. 线段树固定马蜂

线段树是用户风格最明确的数据结构之一。

使用以下宏：

```cpp
#define mid (((pr-pl)>>1)+pl)
#define ls (p<<1)
#define rs (p<<1|1)
```

类名优先使用 `SegTree`，实例名优先使用 `sgt`。

节点采用嵌套结构体：

```cpp
class SegTree {
    struct Node {
        int sum,tag;
    } seg[N<<2];
    int n;

    // 私有辅助函数

    public:
    // 对外接口
} sgt;
```

内部递归参数顺序：

```cpp
void build(int p,int pl,int pr);
void modify(int p,int pl,int pr,int l,int r,int d);
int query(int p,int pl,int pr,int l,int r);
```

完整覆盖判断：

```cpp
if(l<=pl&&pr<=r)
```

递归调用：

```cpp
if(l<=mid) modify(ls,pl,mid,l,r,d);
if(mid+1<=r) modify(rs,mid+1,pr,l,r,d);
```

查询通常使用：

```cpp
int res=0;
if(l<=mid) res+=query(ls,pl,mid,l,r);
if(mid+1<=r) res+=query(rs,mid+1,pr,l,r);
return res;
```

维护函数命名为 `pushup`、`pushdown`，需要时可以增加 `cover` 等辅助函数。

对外接口通常为：

```cpp
void build(int _n) {
    n=_n;
    build(1,1,n);
}

void modify(int l,int r,int d) {
    modify(1,1,n,l,r,d);
}
```

根据实际维护信息决定 Node 的成员、懒标记含义和初始值，不机械照搬其他线段树的实现。

类定义结束后必须取消相关宏：

```cpp
#undef mid
#undef ls
#undef rs
```

## 8. 动态开点与二进制 Trie

优先使用静态节点池：

```cpp
class BinTrie {
    struct Node {
        int sum,xr;
        array<int,2> son;
    };

    Node tr[N<<5];
    int tot;
};
```

使用整数编号代表节点。

空节点通常编号为 0。

动态开点：

```cpp
if(!p) p=++tot;
```

允许通过引用直接修改节点编号：

```cpp
void modify(int &p,int dep,int x,int d);
```

复杂节点允许通过结构化绑定访问成员。

节点池大小根据算法空间复杂度确定，不能盲目使用 `N<<5`。

## 9. 图论

默认优先使用定长邻接表数组，而非链式前向星。

无权图：

```cpp
vector<int> g[N];
```

带权图或带边编号的图：

```cpp
vector<array<int,2> > g[N];
```

带权边表：

```cpp
vector<array<int,3> > e;
```

遍历方式：

```cpp
for(int to:g[p]) {
    // ...
}

for(auto [to,w]:g[p]) {
    // ...
}

for(auto [to,id]:g[p]) {
    // ...
}
```

当前节点优先使用 p，邻接节点优先使用 to。

链式前向星不作为默认要求，但在需要严格控制空间、快速访问反向边或特殊网络流实现时可以使用。

图论算法应尽量避免强制绑定其他不必要的算法模块。

例如 Tarjan 可以只负责判桥，DSU 负责非桥边合并，桥树由使用者按需建立。

### Tarjan

常用变量：

```cpp
int dfn[N],low[N],cnt;
bool bridge[M];
```

基本递归风格：

```cpp
void tarjan(int p,int faid) {
    dfn[p]=low[p]=++cnt;
    for(auto [to,id]:g[p]) {
        if(id==faid) continue;
        if(!dfn[to]) {
            tarjan(to,id);
            low[p]=min(low[p],low[to]);
            if(low[to]>dfn[p]) bridge[id]=true;
        } else {
            low[p]=min(low[p],dfn[to]);
        }
    }
}
```

必须区分有向图 SCC、无向图边双、点双、割点和桥的算法差异。

无向图判桥应正确处理重边，优先通过边编号跳过父边。

通用板子应根据需求遍历所有连通分量。

### Dijkstra

优先使用：

```cpp
vector<array<int,2> > g[N];
int dis[N];
bool vis[N];
```

小根堆存储 `{距离,节点编号}`。

```cpp
priority_queue<array<int,2>,vector<array<int,2> >,greater<array<int,2> > > pq;
```

弹出和遍历：

```cpp
auto [d,p]=pq.top();
pq.pop();

for(auto [to,w]:g[p]) {
    // ...
}
```

可以使用 vis 定点，也可以采用过期状态判断，但不需要同时使用两种机制。

确保距离类型和 INF 足够大，并说明非负边权的适用条件。

## 10. 树论

树使用：

```cpp
vector<int> g[N];
```

DFS 风格：

```cpp
void dfs(int p,int fat) {
    for(int to:g[p]) {
        if(to==fat) continue;
        dfs(to,p);
    }
}
```

HLD 优先采用两遍 DFS：

- dfs1 维护 fa、dep、siz、hson。
- dfs2 维护 dfn、rank、top。
- 优先递归重儿子，再递归轻儿子。

重儿子选择：

```cpp
if(!hson[p] || siz[hson[p]]<siz[to])
    hson[p]=to;
```

链顶继承优先采用：

```cpp
if(hson[fat]==p) top[p]=top[fat];
else top[p]=p;
```

子树对应区间：

```cpp
[dfn[x],dfn[x]+siz[x]-1]
```

子树接口可以使用 `modTot`、`queryTot`。

路径接口可以使用 `modPath`、`queryPath`。

根到节点的路径跳链：

```cpp
while(x) {
    int t=top[x];
    // 操作当前链
    x=fa[t];
}
```

通用 HLD 应根据实际需求提供任意两点路径操作，而不是只支持根到节点。

允许 HLD 直接内嵌 SegTree。

## 11. 数论与数学

简单数论算法优先使用全局函数，不默认封装 Math 类或 ModInt。

使用普通整数和直接取模。

快速幂参考：

```cpp
int qpow(int x,int y) {
    int res=1;
    while(y) {
        if(y&1) res=res*x%MODP;
        y>>=1;
        x=x*x%MODP;
    }
    return res;
}
```

逆元：

```cpp
int inv(int x) {
    return qpow(x,MODP-2);
}
```

注意该逆元实现要求相应的质数模数及可逆条件。

阶乘预处理：

```cpp
int peng[N];
void pre(int n) {
    peng[0]=1;
    for(int i=1;i<=n;i++)
        peng[i]=peng[i-1]*i%MODP;
}
```

组合数函数命名为：

```cpp
int C(int n,int m);
```

非法组合数参数返回 0。

根据调用频率决定是否预处理逆阶乘，不必机械保留每次调用快速幂求逆的实现。

线性筛允许使用 `vector<int>` 存储素数，配合定长标记数组。

扩展欧几里得、CRT、莫比乌斯反演、多项式等进阶数论缺少可靠的原创马蜂样本。实现时根据已有规则迁移，不要声称某种实现是用户原本的固定习惯。

## 12. 字符串

优先使用 `string`。

允许通过添加前置哨兵将字符串转为 1-based 下标。

例如：

```cpp
s=" "+s;
```

KMP 的失配数组优先命名为 `fail`。

允许通过拼接模式串、分隔符、文本串求前缀函数实现 KMP，也允许使用传统的模式串预处理与文本匹配方式。

必须正确处理真前缀、失配跳转、匹配位置转换和分隔符的适用条件。

普通 Trie 使用：

```cpp
int trie[N][26];
```

不默认引入 Node 结构体。

AC 自动机也优先使用：

```cpp
class AC {
    int trie[N][26],fail[N],ed[N],tot;

    public:
    void insert(string s);
    void build();
    int query(string s);
} ac;
```

- 根节点通常编号为 0。
- 使用 STL queue 进行 BFS。
- 使用 fail 数组维护失配指针。
- 可以补全 Trie 图转移。
- 根据实际问题决定统计出现次数、出现过的模式串数量，还是每个模式串的出现次数。
- 注意 build 后的转移表可能不再是原始 Trie。
- 01-Trie 与普通 Trie 可以采用不同的存储方式。

## 13. 没有原创样本的算法

用户目前缺少网络流、平衡树、部分进阶数论、进阶字符串、计算几何等算法的原创参考代码。

编写这些板子时：

- 从已确认的排版、命名、封装、存图和内存管理习惯推导。
- 优先采用经典、简洁、稳定的竞赛实现。
- 不必为了强行复现马蜂而改变可靠的算法设计。
- 如果存在多个实现方式，选择容易理解、手写、修改和调试的版本。
- 不将模型自行决定的接口和实现方式描述为用户已有习惯。
- 如果用户修改了生成结果，后续优先参考修改后的版本。

## 14. Notebook 特殊要求

本仓库的算法文件是用于 LaTeX 排版的代码片段，而不是完整的 C++ 可执行程序。

因此：

- 不重复添加 `#include<bits/stdc++.h>`。
- 不重复添加 `using namespace std;`。
- 不重复添加 `#define int long long`。
- 不添加不必要的 main 函数。
- 允许引用外部定义的 N、M、MODP、INF 等常量。
- 不要求不同算法文件能够同时编译。
- 不要求每个算法文件能够独立编译。
- 不为了通过独立编译而增加无意义的上下文。
- 不修改自动生成的 LaTeX 索引文件。
- 不将测试程序混入正式板子目录。
- 不擅自生成整个算法目录下的所有模板。

每个板子尽量包含：

1. 必要的状态变量和算法实现。
2. 必要的初始化方法。
3. 清晰、简洁的使用接口。
4. 简短的适用条件、复杂度和必要注意事项。

注释使用中文，只解释关键逻辑，不为每一行代码添加教学性注释。

详细算法原理、数学推导和公式可以放入对应的 LaTeX 正文文件。

## 15. 正确性与验板

代码风格不能凌驾于正确性之上。

特别注意：

- 数组容量。
- 整数溢出。
- 节点池容量。
- 递归深度。
- 多测残留状态。
- 重边、自环和非连通图。
- 空区间。
- 下标边界。
- 懒标记初始值。
- 模数和逆元的适用条件。
- STL 容器的空状态。
- 静态全局零初始化与重复 init 的区别。

允许修正用户参考代码中的 Bug，但不允许为了所谓最佳实践擅自重构正确代码。

需要测试时，在独立 tests 目录或临时文件中补充完整上下文，测试结束后保留必要的验板程序。

没有实际执行测试时，不得声称代码已经通过测试。

## 16. 参考样本及优先级

用户近期原创参考代码：

P6564.cpp
P14259.cpp
P8769.cpp
P5579.cpp
P3045.cpp
P6821.cpp
P14374.cpp
P4198.cpp
P2824.cpp
P6623.cpp
P6665.cpp
P2953.cpp
P3924.cpp
P6327.cpp

以及后续提供的 HLD、Tarjan 判桥与 DSU 缩点、快速幂、组合数、KMP 等代码。

其中 P6665 尚未完成，只参考风格。

部分 Tarjan、Dijkstra、exgcd 和线性筛代码来自 OI Wiki 或在其基础上修改，只参考算法结构及用户实际修改的部分，不将原作者的代码风格视为用户习惯。

AC 自动机实现经过用户确认基本符合其习惯，但不是完整原创样本。

发生风格冲突时，按以下优先级处理：

1. 用户当前的明确要求。
2. 用户近期亲自编写或修改的代码。
3. 用户明确确认的马蜂规范。
4. 现有参考样本中反复出现的习惯。
5. 根据已有风格进行合理推导。
6. 通用竞赛编程习惯。

## 17. 执行原则

收到算法模板编写任务时，先检查仓库中是否存在相关实现，再按照上述规范完成用户指定的算法。

不要擅自修改其他算法。

不要批量生成未经请求的模板。

不要为了统一风格而重新格式化用户已有文件。

代码应该像用户本人在充分理解算法后能够写出的竞赛代码，而不是一个工业 C++ 库。

最终目标：简洁、正确、熟悉、容易手写、容易调试、适合 ICPC 现场使用。
