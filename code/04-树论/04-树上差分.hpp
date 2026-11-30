// 树上差分
// 优先级 S
// 外部准备 g、fa、lca；用 HLD 时可引用 hld.g、hld.fa。点差分与边差分分开维护。
long long dp[N],de[N];

void add(int u,int v,long long x) {
    int w=lca(u,v);
    dp[u]+=x,dp[v]+=x,dp[w]-=x,dp[fa[w]]-=x;
    de[u]+=x,de[v]+=x,de[w]-=2*x;
}

void collect(int p,int fat) {
    for(int to:g[p]) if(to!=fat) {
        collect(to,p),dp[p]+=dp[to],de[p]+=de[to];
    }
}
// 收集后 dp[u] 是点权，de[u] 是 u 到父亲的边权；每组清零。
