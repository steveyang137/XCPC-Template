// Bellman-Ford
// 优先级 B
// 返回是否不存在从 s 可达的负环。保证松弛的和不溢出。
array<long long,3> e[M];
long long dis[N];

bool solve(int n,int m,int s) {
    fill(dis+1,dis+n+1,INF);
    dis[s]=0;
    for(int i=1;i<=n;i++) {
        bool ok=0;
        for(int j=1;j<=m;j++) {
            auto [u,v,w]=e[j];
            if(dis[u]==INF||dis[v]<=dis[u]+w) continue;
            dis[v]=dis[u]+w,ok=1;
        }
        if(!ok) return 1;
    }
    return 0;
}
