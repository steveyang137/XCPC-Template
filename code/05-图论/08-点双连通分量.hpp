// 点双连通分量
// 优先级 S
// 无向图。同一边两端 id 相同且非零，自环忽略，孤立点单独成块。
vector<array<int,2> > g[N];
vector<vector<int> > bcc;
int dfn[N],low[N],st[N],tot,top;

void tarjan(int p,int faid) {
    dfn[p]=low[p]=++tot,st[++top]=p;
    for(auto [to,id]:g[p]) if(id!=faid&&to!=p) {
        if(!dfn[to]) {
            tarjan(to,id),low[p]=min(low[p],low[to]);
            if(low[to]>=dfn[p]) {
                vector<int> a{p};
                do a.push_back(st[top--]); while(a.back()!=to);
                bcc.push_back(move(a));
            }
        } else low[p]=min(low[p],dfn[to]);
    }
}

void solve(int n) {
    tot=top=0,bcc.clear(),fill(dfn+1,dfn+n+1,0);
    for(int p=1;p<=n;p++) if(!dfn[p]) {
        int cnt=bcc.size();
        tarjan(p,0),--top;
        if((int)bcc.size()==cnt) bcc.push_back({p});
    }
}
