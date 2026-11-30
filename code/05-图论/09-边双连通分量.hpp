// 边双连通分量
// 优先级 S
// 无向图，id 从 1 开始。去掉桥后的连通块即边双。
vector<array<int,2> > g[N];
int dfn[N],low[N],bel[N],tot,cnt;
bool bridge[M];

void tarjan(int p,int faid) {
    dfn[p]=low[p]=++tot;
    for(auto [to,id]:g[p]) if(id!=faid) {
        if(!dfn[to]) {
            tarjan(to,id),low[p]=min(low[p],low[to]);
            bridge[id]=low[to]>dfn[p];
        } else low[p]=min(low[p],dfn[to]);
    }
}

void mark(int p) {
    bel[p]=cnt;
    for(auto [to,id]:g[p]) if(!bridge[id]&&!bel[to]) mark(to);
}

void solve(int n,int m) {
    fill(dfn+1,dfn+n+1,0),fill(bel+1,bel+n+1,0),fill(bridge+1,bridge+m+1,0);
    tot=cnt=0;
    for(int p=1;p<=n;p++) if(!dfn[p]) tarjan(p,0);
    for(int p=1;p<=n;p++) if(!bel[p]) ++cnt,mark(p);
}
