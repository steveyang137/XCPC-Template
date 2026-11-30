// Kruskal
// 优先级 A
array<long long,3> e[M];
int fa[N],siz[N];

int find(int u) { return fa[u]==u?u:fa[u]=find(fa[u]); }

optional<long long> kruskal(int n,int m) {
    sort(e+1,e+m+1,[](auto a,auto b) { return a[2]<b[2]; });
    for(int i=1;i<=n;i++) fa[i]=i,siz[i]=1;
    long long ans=0;
    int cnt=0;
    for(int i=1;i<=m;i++) {
        auto [u,v,w]=e[i];
        u=find(u),v=find(v);
        if(u==v) continue;
        if(siz[u]<siz[v]) swap(u,v);
        fa[v]=u,siz[u]+=siz[v],ans+=w,++cnt;
    }
    if(cnt!=n-1) return nullopt;
    return ans;
}
