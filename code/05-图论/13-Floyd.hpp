// Floyd
// 优先级 S
// 无穷取足够大的 INF，有限路径与中间和均须可表示。
long long dis[N][N];

void init(int n) {
    for(int i=1;i<=n;i++) fill(dis[i]+1,dis[i]+n+1,INF),dis[i][i]=0;
}

void add(int u,int v,long long w) { dis[u][v]=min(dis[u][v],w); }

void solve(int n) {
    for(int k=1;k<=n;k++)
        for(int i=1;i<=n;i++) if(dis[i][k]!=INF)
            for(int j=1;j<=n;j++) if(dis[k][j]!=INF)
                dis[i][j]=min(dis[i][j],dis[i][k]+dis[k][j]);
}
