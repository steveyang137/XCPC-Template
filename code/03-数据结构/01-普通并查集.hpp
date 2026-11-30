// 普通并查集
// 优先级 A
class DSU {
    int fa[N],siz[N];
public:
    void init(int n) {
        for(int i=1;i<=n;i++) fa[i]=i,siz[i]=1;
    }

    int find(int u) {
        return u==fa[u]?u:fa[u]=find(fa[u]);
    }

    bool merge(int u,int v) {
        u=find(u),v=find(v);
        if(u==v) return 0;
        if(siz[u]<siz[v]) swap(u,v);
        fa[v]=u,siz[u]+=siz[v];
        return 1;
    }

    int size(int u) { return siz[find(u)]; }
};
