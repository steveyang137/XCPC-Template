// 静态点分治
// 优先级 S*
// 统计距离 <= lim 的无序点对。边权和路径长度用 long long。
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

    void get(int p,int fat,long long d,vector<long long> &a) {
        a.push_back(d);
        for(auto [to,w]:g[p]) if(to!=fat&&!vis[to]) get(to,p,d+w,a);
    }

    long long count(vector<long long> &a) {
        sort(a.begin(),a.end());
        long long ans=0;
        for(int l=0,r=(int)a.size()-1;l<r;) {
            if((__int128)a[l]+a[r]<=lim) ans+=r-l++;
            else --r;
        }
        return ans;
    }

    long long solve(int u) {
        int n=dfs(u,0),p=find(u,0,n);
        vis[p]=1;
        vector<long long> a{0};
        long long ans=0;
        for(auto [to,w]:g[p]) if(!vis[to]) {
            vector<long long> b;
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

    long long query(int k) { lim=k; return solve(1); } // 每次 init 后只调用一次
};
