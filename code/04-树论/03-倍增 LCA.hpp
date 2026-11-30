// 倍增 LCA
// 优先级 S
// L 须覆盖树高。多测先清空邻接表。
constexpr int L=20;
vector<int> g[N];
int dep[N],fa[N][L];

void dfs(int p,int fat) {
    fa[p][0]=fat,dep[p]=dep[fat]+1;
    for(int j=1;j<L;j++) fa[p][j]=fa[fa[p][j-1]][j-1];
    for(int to:g[p]) if(to!=fat) dfs(to,p);
}

int lca(int u,int v) {
    if(dep[u]<dep[v]) swap(u,v);
    for(int j=L-1;j>=0;j--)
        if(dep[fa[u][j]]>=dep[v]) u=fa[u][j];
    if(u==v) return u;
    for(int j=L-1;j>=0;j--)
        if(fa[u][j]!=fa[v][j]) u=fa[u][j],v=fa[v][j];
    return fa[u][0];
}
