// 换根 DP
// 优先级 A
// ans[u] 为 u 到其余点的距离和。
vector<array<int,2> > g[N];
int siz[N];
long long ans[N];

void dfs1(int p,int fat,long long dep) {
    siz[p]=1;
    for(auto [to,w]:g[p]) if(to!=fat) {
        dfs1(to,p,dep+w),siz[p]+=siz[to],ans[1]+=dep+w;
    }
}

void dfs2(int p,int fat,int n) {
    for(auto [to,w]:g[p]) if(to!=fat) {
        ans[to]=ans[p]+(n-2LL*siz[to])*w;
        dfs2(to,p,n);
    }
}

void solve(int n) { ans[1]=0,dfs1(1,0,0),dfs2(1,0,n); }
