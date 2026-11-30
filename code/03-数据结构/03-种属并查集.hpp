// 种属并查集
// 优先级 S
// d 为种类差 mod K。食物链取 K=3，同类 w=0，u 吃 v 取 w=1。
class DSU {
    int fa[N],siz[N],d[N],k;
public:
    void init(int n,int K) {
        k=K;
        for(int i=1;i<=n;i++) fa[i]=i,siz[i]=1,d[i]=0;
    }

    int find(int u) {
        if(u==fa[u]) return u;
        int p=fa[u];
        fa[u]=find(p),d[u]=(d[u]+d[p])%k;
        return fa[u];
    }

    bool merge(int u,int v,int w) {
        int x=find(u),y=find(v);
        w=((w+d[v]-d[u])%k+k)%k;
        if(x==y) return !w;
        if(siz[x]<siz[y]) swap(x,y),w=(k-w)%k;
        fa[y]=x,d[y]=(k-w)%k,siz[x]+=siz[y];
        return 1;
    }
};
