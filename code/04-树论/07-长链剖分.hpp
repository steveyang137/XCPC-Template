// 长链剖分
// 优先级 B*
// 适用 静态树上大量在线查询第 k 级祖先，需要常数查询。
// 用法 填好 g，先 dfs1(root,0) 再 dfs2(root,root)。jump(u,k) 查祖先，越过根返回 0。
// 长儿子按子树高度选。预处理 O(n log n)，在线第 k 级祖先 O(1)。
constexpr int L=20;
vector<int> g[N],up[N],dn[N];
int fa[L][N],dep[N],len[N],son[N],top[N];

void dfs1(int p,int fat) {
    fa[0][p]=fat,dep[p]=dep[fat]+1,len[p]=1,son[p]=0;
    for(int j=1;j<L;j++) fa[j][p]=fa[j-1][fa[j-1][p]];
    for(int to:g[p]) if(to!=fat) {
        dfs1(to,p);
        if(len[to]+1>len[p]) len[p]=len[to]+1,son[p]=to;
    }
}

void dfs2(int p,int t) {
    top[p]=t;
    if(p==t) {
        up[t].clear(),dn[t].clear();
        for(int i=0,to=p;i<len[p];i++,to=son[to]) dn[t].push_back(to);
        for(int i=0,to=p;i<len[p];i++,to=fa[0][to]) up[t].push_back(to);
    }
    if(son[p]) dfs2(son[p],t);
    for(int to:g[p]) if(to!=fa[0][p]&&to!=son[p]) dfs2(to,to);
}

int jump(int u,int k) {
    if(k>=dep[u]) return 0;
    if(!k) return u;
    int j=63-__builtin_clzll(k);
    u=fa[j][u],k-=1LL<<j;
    int p=top[u],d=dep[u]-dep[p]-k;
    return d<0?up[p][-d]:dn[p][d];
}
