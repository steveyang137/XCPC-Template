// 动态点分治
// 优先级 B*
// 适用 边权非负的静态树上点可反复激活或关闭，需要最近激活点距离。
// 用法 init(n)、add 加边、build()，modify(u,true/false) 设状态，query(u) 无激活点时返回 -1。
// 边权非负。修改点的激活状态，询问最近激活点距离。
class Centroid {
    static constexpr int L=20;
    vector<array<int,2> > g[N];
    multiset<int> s[N];
    int dis[N][L];
    int siz[N],fa[N],dep[N];
    bool vis[N],on[N];

    int dfs(int p,int fat) {
        siz[p]=1;
        for(auto [to,w]:g[p]) if(to!=fat&&!vis[to]) siz[p]+=dfs(to,p);
        return siz[p];
    }

    int find(int p,int fat,int n) {
        for(auto [to,w]:g[p]) if(to!=fat&&!vis[to]&&siz[to]>n/2) return find(to,p,n);
        return p;
    }

    void get(int p,int fat,int d,int w) {
        dis[p][d]=w;
        for(auto [to,x]:g[p]) if(to!=fat&&!vis[to]) get(to,p,d,w+x);
    }

    void build(int u,int p,int d) {
        int n=dfs(u,0),x=find(u,0,n);
        fa[x]=p,dep[x]=d,get(x,0,d,0),vis[x]=1;
        for(auto [to,w]:g[x]) if(!vis[to]) build(to,x,d+1);
    }

public:
    void init(int n) {
        for(int i=1;i<=n;i++) g[i].clear(),s[i].clear(),vis[i]=on[i]=0;
    }

    void add(int u,int v,int w) { g[u].push_back({v,w}),g[v].push_back({u,w}); }

    void build() { build(1,0,0); }

    void modify(int u,bool v) {
        if(on[u]==v) return;
        on[u]=v;
        for(int x=u;x;x=fa[x]) {
            auto d=dis[u][dep[x]];
            if(v) s[x].insert(d);
            else s[x].erase(s[x].find(d));
        }
    }

    int query(int u) {
        int ans=LLONG_MAX;
        for(int x=u;x;x=fa[x])
            if(!s[x].empty()) ans=min(ans,*s[x].begin()+dis[u][dep[x]]);
        return ans==LLONG_MAX?-1:ans;
    }
};
