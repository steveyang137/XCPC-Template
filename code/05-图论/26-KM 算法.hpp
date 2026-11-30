// KM 算法
// 优先级 B*
// n*n 完全二分图最大权完备匹配，O(n^3)。match[j] 是右点 j 的匹配。
long long w[N][N],u[N],v[N],dis[N];
int match[N],pre[N];
bool vis[N];

long long solve(int n) {
    fill(u,u+n+1,0),fill(v,v+n+1,0),fill(match,match+n+1,0);
    for(int i=1;i<=n;i++) {
        match[0]=i;
        fill(dis+1,dis+n+1,LLONG_MAX),fill(vis,vis+n+1,0);
        int j=0;
        do {
            vis[j]=1;
            int x=match[j],k=0;
            long long d=LLONG_MAX;
            for(int y=1;y<=n;y++) if(!vis[y]) {
                long long c=-w[x][y]-u[x]-v[y];
                if(c<dis[y]) dis[y]=c,pre[y]=j;
                if(dis[y]<d) d=dis[y],k=y;
            }
            for(int y=0;y<=n;y++) {
                if(vis[y]) u[match[y]]+=d,v[y]-=d;
                else dis[y]-=d;
            }
            j=k;
        } while(match[j]);
        for(int k;j;j=k) k=pre[j],match[j]=match[k];
    }
    long long ans=0;
    for(int i=1;i<=n;i++) ans+=w[match[i]][i];
    return ans;
}
