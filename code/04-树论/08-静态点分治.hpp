// 静态点分治
// 优先级 S*
// 适用 静态带权树上统计距离不超过给定上限的无序点对。
// 用法 init(n) 后逐边 add(u,v,w)，最后调用一次 query(k)。更换阈值时重新初始化和加边。
// 统计距离 <= lim 的无序点对。边权和路径长度用 有符号 64 位。
class Centroid {
    vector<array<int,2> > g[N];
    int siz[N],lim;
    bool vis[N];

    int dfs(int p,int fat) {
        siz[p]=1;
        for(auto [to,w]:g[p]) if(to!=fat&&!vis[to]) siz[p]+=dfs(to,p);
        return siz[p];
    }

    int find(int p,int fat,int n) {
        for(auto [to,w]:g[p]) if(to!=fat&&!vis[to]&&siz[to]>n/2) return find(to,p,n);
        return p;
    }

    void get(int p,int fat,int d,vector<int> &a) {
        a.push_back(d);
        for(auto [to,w]:g[p]) if(to!=fat&&!vis[to]) get(to,p,d+w,a);
    }

    int count(vector<int> &a) {
        sort(a.begin(),a.end());
        int ans=0;
        for(int l=0,r=(int)a.size()-1;l<r;) {
            if((__int128)a[l]+a[r]<=lim) ans+=r-l++;
            else --r;
        }
        return ans;
    }

    int solve(int u) {
        int n=dfs(u,0),p=find(u,0,n);
        vis[p]=1;
        vector<int> a{0};
        int ans=0;
        for(auto [to,w]:g[p]) if(!vis[to]) {
            vector<int> b;
            get(to,p,w,b),ans-=count(b);
            a.insert(a.end(),b.begin(),b.end());
        }
        ans+=count(a);
        for(auto [to,w]:g[p]) if(!vis[to]) ans+=solve(to);
        return ans;
    }

public:
    void init(int n) {
        for(int i=1;i<=n;i++) g[i].clear(),vis[i]=0;
    }

    void add(int u,int v,int w) { g[u].push_back({v,w}),g[v].push_back({u,w}); }

    int query(int k) { lim=k; return solve(1); } // 每次 init 后只调用一次
};
