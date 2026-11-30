// Tarjan 割点
// 优先级 S
// 无向边两端使用相同 id，id 从 1 开始。
vector<array<int,2> > g[N];
int dfn[N],low[N],tot;
bool cut[N];

void tarjan(int p,int faid) {
    dfn[p]=low[p]=++tot;
    int cnt=0;
    for(auto [to,id]:g[p]) if(id!=faid) {
        if(!dfn[to]) {
            tarjan(to,id),low[p]=min(low[p],low[to]),++cnt;
            if(faid&&low[to]>=dfn[p]) cut[p]=1;
        } else low[p]=min(low[p],dfn[to]);
    }
    if(!faid&&cnt>1) cut[p]=1;
}

void solve(int n) {
    tot=0,fill(dfn+1,dfn+n+1,0),fill(cut+1,cut+n+1,0);
    for(int p=1;p<=n;p++) if(!dfn[p]) tarjan(p,0);
}
