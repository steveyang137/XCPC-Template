// 差分约束
// 优先级 S
// x[v]-x[u]<=w 建边 u->v。solve 为真时 dis 即一组可行解。
array<long long,3> e[M];
long long dis[N];
int cnt;

void init() { cnt=0; }

void add(int u,int v,long long w) { e[++cnt]={u,v,w}; }

bool solve(int n) {
    fill(dis+1,dis+n+1,0);
    for(int i=1;i<=n;i++) {
        bool ok=0;
        for(int j=1;j<=cnt;j++) {
            auto [u,v,w]=e[j];
            if(dis[v]>dis[u]+w) dis[v]=dis[u]+w,ok=1;
        }
        if(!ok) return 1;
    }
    return 0;
}
