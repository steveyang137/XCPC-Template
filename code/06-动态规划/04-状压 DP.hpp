// 状压 DP
// 优先级 A
// 有向 Hamilton 路径最短路，0-based，从 s 到 t，n 需足够小。
long long w[N][N];

long long solve(int n,int s,int t) {
    int m=1LL<<n;
    vector<vector<long long> > dp(m,vector<long long>(n,INF));
    dp[1LL<<s][s]=0;
    for(int i=0;i<m;i++) for(int u=0;u<n;u++) if(dp[i][u]!=INF)
        for(int v=0;v<n;v++) if(!(i>>v&1)&&w[u][v]!=INF) {
            int j=i|1LL<<v;
            dp[j][v]=min(dp[j][v],dp[i][u]+w[u][v]);
        }
    return dp[m-1][t];
}
