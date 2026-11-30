// Tarjan 割边
// 优先级 S
// 无向边两端使用相同 id，id 从 1 开始。支持重边。
vector<array<int,2> > g[N];
int dfn[N],low[N],tot;
bool bridge[M];

void tarjan(int p,int faid) {
    dfn[p]=low[p]=++tot;
    for(auto [to,id]:g[p]) if(id!=faid) {
        if(!dfn[to]) {
            tarjan(to,id),low[p]=min(low[p],low[to]);
            if(low[to]>dfn[p]) bridge[id]=1;
        } else low[p]=min(low[p],dfn[to]);
    }
}

void solve(int n,int m) {
    tot=0,fill(dfn+1,dfn+n+1,0),fill(bridge+1,bridge+m+1,0);
    for(int p=1;p<=n;p++) if(!dfn[p]) tarjan(p,0);
}
