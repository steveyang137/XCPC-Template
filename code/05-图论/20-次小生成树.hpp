// 次小生成树
// 优先级 A*
// 适用 连通无向图求严格次小生成树，允许有多棵同权最小生成树。
// 用法 填 e[1..m] 后 solve(n,m)，e 会被重排，图不连通或没有严格更重的树时返回 nullopt。
// 严格次小生成树，边权不得取 LLONG_MIN，L 覆盖树深。
struct Edge { int u,v; int w; bool vis; } e[M];
constexpr int L=20;
using P=pair<int,int>;
vector<array<int,2> > g[N];
int fa[N],dep[N],up[N][L];
P mx[N][L];

int find(int u) { return fa[u]==u?u:fa[u]=find(fa[u]); }

P merge(P a,P b) {
    if(a.first<b.first) swap(a,b);
    a.second=max(a.second,a.first==b.first?b.second:b.first);
    return a;
}

void dfs(int p,int fat,int pre) {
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

optional<int> solve(int n,int m) {
    for(int i=1;i<=n;i++) fa[i]=i,g[i].clear();
    sort(e+1,e+m+1,[](Edge a,Edge b) { return a.w<b.w; });
    int sum=0;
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
    optional<int> ans;
    for(int i=1;i<=m;i++) {
        auto [u,v,w,ok]=e[i];
        if(ok||u==v) continue;
        auto [a,b]=query(u,v);
        int x=w==a?b:a;
        if(x!=LLONG_MIN) {
            int s=(__int128)sum+w-x;
            if(!ans||s<*ans) ans=s;
        }
    }
    return ans;
}
