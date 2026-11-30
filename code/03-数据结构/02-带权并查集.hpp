// 带权并查集
// 优先级 S
// d[u]=val[u]-val[fa[u]]；merge 约束 val[u]-val[v]=w。
class DSU {
    int fa[N],siz[N];
    long long d[N];
public:
    void init(int n) {
        for(int i=1;i<=n;i++) fa[i]=i,siz[i]=1,d[i]=0;
    }

    int find(int u) {
        if(u==fa[u]) return u;
        int p=fa[u];
        fa[u]=find(p),d[u]+=d[p];
        return fa[u];
    }

    bool merge(int u,int v,long long w) {
        int x=find(u),y=find(v);
        w+=d[v]-d[u];
        if(x==y) return w==0;
        if(siz[x]<siz[y]) swap(x,y),w=-w;
        fa[y]=x,d[y]=-w,siz[x]+=siz[y];
        return 1;
    }

    bool query(int u,int v,long long &w) {
        if(find(u)!=find(v)) return 0;
        w=d[u]-d[v];
        return 1;
    }
};
