// Tarjan SCC 缩点
// 优先级 S
vector<int> g[N],ng[N];
int dfn[N],low[N],bel[N],st[N],tot,top,cnt;

void tarjan(int p) {
    dfn[p]=low[p]=++tot,st[++top]=p;
    for(int to:g[p]) {
        if(!dfn[to]) tarjan(to),low[p]=min(low[p],low[to]);
        else if(!bel[to]) low[p]=min(low[p],dfn[to]);
    }
    if(low[p]!=dfn[p]) return;
    ++cnt;
    for(int to=0;to!=p;) to=st[top--],bel[to]=cnt;
}

void solve(int n) {
    fill(dfn+1,dfn+n+1,0),fill(bel+1,bel+n+1,0);
    for(int i=1;i<=n;i++) ng[i].clear();
    tot=top=cnt=0;
    for(int p=1;p<=n;p++) if(!dfn[p]) tarjan(p);
    for(int p=1;p<=n;p++)
        for(int to:g[p]) if(bel[p]!=bel[to]) ng[bel[p]].push_back(bel[to]);
    for(int p=1;p<=cnt;p++) {
        auto &a=ng[p];
        sort(a.begin(),a.end()),a.erase(unique(a.begin(),a.end()),a.end());
    }
}
