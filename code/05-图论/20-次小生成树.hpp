// 次小生成树
// 优先级 A*
// 严格次小生成树，边权不得取 LLONG_MIN，L 覆盖树深。
struct Edge { int u,v; long long w; bool vis; } e[M];
constexpr int L=20;
using P=pair<long long,long long>;
vector<array<long long,2> > g[N];
int fa[N],dep[N],up[N][L];
P mx[N][L];

int find(int u) { return fa[u]==u?u:fa[u]=find(fa[u]); }

P merge(P a,P b) {
    if(a.first<b.first) swap(a,b);
    a.second=max(a.second,a.first==b.first?b.second:b.first);
    return a;
}

void dfs(int p,int fat,long long pre) {
    dep[p]=dep[fat]+1,up[p][0]=fat,mx[p][0]={pre,LLONG_MIN};
    for(int j=1;j<L;j++) {
        int to=up[p][j-1];
        up[p][j]=up[to][j-1],mx[p][j]=merge(mx[p][j-1],mx[to][j-1]);
    }
    for(auto [to,w]:g[p]) if(to!=fat) dfs(to,p,w);
}

P query(int u,int v) {
    P ans={LLONG_MIN,LLONG_MIN};
    if(dep[u]<dep[v]) swap(u,v);
    for(int j=L-1;j>=0;j--) if(dep[u]-dep[v]>=1LL<<j)
        ans=merge(ans,mx[u][j]),u=up[u][j];
    if(u==v) return ans;
    for(int j=L-1;j>=0;j--) if(up[u][j]!=up[v][j]) {
        ans=merge(ans,merge(mx[u][j],mx[v][j]));
        u=up[u][j],v=up[v][j];
    }
    return merge(ans,merge(mx[u][0],mx[v][0]));
}

optional<long long> solve(int n,int m) {
    for(int i=1;i<=n;i++) fa[i]=i,g[i].clear();
    sort(e+1,e+m+1,[](Edge a,Edge b) { return a.w<b.w; });
    long long sum=0;
    int cnt=0;
    for(int i=1;i<=m;i++) {
        auto &[u,v,w,ok]=e[i];
        int x=find(u),y=find(v);
        ok=x!=y;
        if(ok) fa[x]=y,sum+=w,++cnt,g[u].push_back({v,w}),g[v].push_back({u,w});
    }
    if(cnt!=n-1) return nullopt;
    fill(mx[0],mx[0]+L,P{LLONG_MIN,LLONG_MIN});
    dfs(1,0,LLONG_MIN);
    optional<long long> ans;
    for(int i=1;i<=m;i++) {
        auto [u,v,w,ok]=e[i];
        if(ok||u==v) continue;
        auto [a,b]=query(u,v);
        long long x=w==a?b:a;
        if(x!=LLONG_MIN) {
            long long s=(__int128)sum+w-x;
            if(!ans||s<*ans) ans=s;
        }
    }
    return ans;
}
