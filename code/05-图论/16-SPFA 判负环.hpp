// SPFA 判负环
// 优先级 S
// 全图判负环，相当于加一个到所有点的零边超级源。
vector<array<long long,2> > g[N];
long long dis[N];
int cnt[N];
bool ins[N];

bool neg(int n) {
    queue<int> q;
    for(int i=1;i<=n;i++) q.push(i),dis[i]=cnt[i]=0,ins[i]=1;
    while(!q.empty()) {
        int p=q.front();
        q.pop(),ins[p]=0;
        for(auto [to,w]:g[p]) if(dis[to]>dis[p]+w) {
            dis[to]=dis[p]+w,cnt[to]=cnt[p]+1;
            if(cnt[to]>=n) return 1;
            if(!ins[to]) q.push(to),ins[to]=1;
        }
    }
    return 0;
}
