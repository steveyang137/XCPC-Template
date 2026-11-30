// 树上莫队
// 优先级 B*
// 适用 静态树上离线统计路径不同颜色数，可以用双倍 DFS 序维护奇偶性。
// 用法 tot 清零后 dfs(root,0)，用 make_query(u,v,lca(u,v),id) 生成询问。离散化颜色后 solve(m,a,q)。
// 树路径不同颜色数，外部提供 lca(u,v)，a 已离散化。
vector<int> g[N];
int in[N],out[N],e[N*2],cnt[N],ans[M],tot;
bool vis[N];
struct Q { int l,r,x,id; };

void dfs(int p,int fat) {
    in[p]=++tot,e[tot]=p;
    for(int to:g[p]) if(to!=fat) dfs(to,p);
    out[p]=++tot,e[tot]=p;
}

Q make_query(int u,int v,int w,int id) {
    if(in[u]>in[v]) swap(u,v);
    if(w==u) return {in[u],in[v],0,id};
    return {out[u],in[v],w,id};
}

void solve(int m,const int a[],Q q[]) {
    int b=max(1LL,(int)sqrt(tot));
    sort(q+1,q+m+1,[&](Q x,Q y) {
        int u=(x.l-1)/b,v=(y.l-1)/b;
        if(u!=v) return u<v;
        return u&1?x.r>y.r:x.r<y.r;
    });
    fill(cnt,cnt+N,0),fill(vis,vis+N,0);
    int l=1,r=0,cur=0;
    auto flip=[&](int u) {
        if(vis[u]) cur-=--cnt[a[u]]==0;
        else cur+=++cnt[a[u]]==1;
        vis[u]^=1;
    };
    for(int i=1;i<=m;i++) {
        auto [x,y,w,id]=q[i];
        while(l>x) flip(e[--l]);
        while(r<y) flip(e[++r]);
        while(l<x) flip(e[l++]);
        while(r>y) flip(e[r--]);
        if(w) flip(w);
        ans[id]=cur;
        if(w) flip(w);
    }
}
