// 树链剖分
// 优先级 S
// 子树 p 的区间为 [dfn[p],dfn[p]+siz[p]-1]。
class HLD {
    int cnt;

    void dfs1(int p,int fat) {
        fa[p]=fat,dep[p]=dep[fat]+1,siz[p]=1,hson[p]=0;
        for(int to:g[p]) {
            if(to==fat) continue;
            dfs1(to,p),siz[p]+=siz[to];
            if(!hson[p]||siz[hson[p]]<siz[to]) hson[p]=to;
        }
    }

    void dfs2(int p,int fat) {
        if(hson[fat]==p) top[p]=top[fat];
        else top[p]=p;
        dfn[p]=++cnt,rank[cnt]=p;
        if(hson[p]) dfs2(hson[p],p);
        for(int to:g[p]) {
            if(to==fat||to==hson[p]) continue;
            dfs2(to,p);
        }
    }

    public:
    vector<int> g[N];
    int fa[N],dep[N],siz[N],hson[N],top[N],dfn[N],rank[N];

    // 每组建树前由调用方清空旧边。
    void init(int root=1) {
        cnt=dep[0]=hson[0]=0;
        dfs1(root,0),dfs2(root,0);
    }

    // 回调接收区间 [l,r]，适用于可交换的路径操作。
    template<class F>
    void solve(int u,int v,F f) {
        while(top[u]!=top[v]) {
            if(dep[top[u]]<dep[top[v]]) swap(u,v);
            f(dfn[top[u]],dfn[u]),u=fa[top[u]];
        }
        if(dep[u]>dep[v]) swap(u,v);
        f(dfn[u],dfn[v]);
    }
} hld;
