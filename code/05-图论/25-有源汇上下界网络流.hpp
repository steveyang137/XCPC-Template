// 有源汇上下界网络流
// 优先级 B*
// 适用 每条有向边都有流量上下界，要最大化非负的源到汇流量。
// 用法 先引入 Dinic，init(n)，add(u,v,l,r) 保存边号。solve(s,t) 无解返回 nullopt，原边流量是 l+mf.flow(id)。
// 使用 Dinic 模板。求可行的非负 s->t 流量中的最大值。
// 原边流量=下界+mf.flow(id)。N、M 须包含辅助点与辅助边。
Dinic mf;
int bal[N];
int n;

void init(int m) {
    n=m,mf.init(n+2),fill(bal+1,bal+n+1,0);
}

int add(int u,int v,int l,int r) {
    bal[u]-=l,bal[v]+=l;
    return mf.add(u,v,r-l);
}

optional<int> solve(int s,int t) {
    int ss=n+1,tt=n+2,id=mf.add(t,s,LLONG_MAX);
    vector<int> a;
    int sum=0;
    for(int i=1;i<=n;i++) {
        if(bal[i]>0) a.push_back(mf.add(ss,i,bal[i])),sum+=bal[i];
        if(bal[i]<0) a.push_back(mf.add(i,tt,-bal[i]));
    }
    if(mf.solve(ss,tt,sum)!=sum) return nullopt;
    int ans=mf.flow(id);
    mf.disable(id);
    for(int i:a) mf.disable(i);
    return ans+mf.solve(s,t,LLONG_MAX-ans);
}
