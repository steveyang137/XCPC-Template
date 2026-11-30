// 2-SAT
// 优先级 S
// 变量 0..n-1。add(u,x,v,y) 加入 (a[u]==x) 或 (a[v]==y)。
class SAT {
    vector<int> g[N<<1];
    int dfn[N<<1],low[N<<1],bel[N<<1],st[N<<1],tot,top,cnt,n;

    void tarjan(int p) {
        dfn[p]=low[p]=++tot,st[++top]=p;
        for(int to:g[p]) {
            if(!dfn[to]) tarjan(to),low[p]=min(low[p],low[to]);
            else if(!bel[to]) low[p]=min(low[p],dfn[to]);
        }
        if(dfn[p]!=low[p]) return;
        ++cnt;
        int to;
        do to=st[top--],bel[to]=cnt; while(to!=p);
    }

public:
    void init(int m) {
        n=m;
        for(int i=0;i<n*2;i++) g[i].clear(),dfn[i]=bel[i]=0;
        tot=top=cnt=0;
    }

    void add(int u,bool x,int v,bool y) {
        u=u*2+x,v=v*2+y;
        g[u^1].push_back(v),g[v^1].push_back(u);
    }

    bool solve(bool ans[]) {
        for(int i=0;i<n*2;i++) if(!dfn[i]) tarjan(i);
        for(int i=0;i<n;i++) {
            int a=bel[i*2],b=bel[i*2+1];
            if(a==b) return 0;
            ans[i]=b<a;
        }
        return 1;
    }
};
