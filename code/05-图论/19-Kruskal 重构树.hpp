// Kruskal 重构树
// 优先级 S
// 升序建森林，连通两点在重构树上的 LCA 权值是最小瓶颈。
array<long long,3> e[M];
int fa[N<<1],ch[N<<1][2],tot;
long long val[N<<1];

int find(int u) { return fa[u]==u?u:fa[u]=find(fa[u]); }

void build(int n,int m) {
    tot=n;
    sort(e+1,e+m+1,[](auto a,auto b) { return a[2]<b[2]; });
    for(int i=1;i<=n;i++) fa[i]=i,ch[i][0]=ch[i][1]=0;
    for(int i=1;i<=m;i++) {
        auto [u,v,w]=e[i];
        u=find(u),v=find(v);
        if(u==v) continue;
        ++tot,fa[tot]=tot,fa[u]=fa[v]=tot;
        ch[tot][0]=u,ch[tot][1]=v,val[tot]=w;
    }
}
// fa 用于找各连通块的根，真正父子关系用 ch。
