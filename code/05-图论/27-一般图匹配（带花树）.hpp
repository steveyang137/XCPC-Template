// 一般图匹配（带花树）
// 优先级 B*
// 适用 无向图不能假定为二分图，求无权最大匹配的边数。
// 用法 Blossom 对象 init(n)、add(u,v) 后 solve()。mate[u]=0 表示未匹配。
// 无向一般图无权最大匹配，O(n^3)。mate[u]=0 表示未匹配。
class Blossom {
    vector<int> g[N];
    int pre[N],bel[N],cnt,vis[N],n;
    bool ins[N],tag[N];

    int lca(int u,int v) {
        ++cnt;
        for(;;swap(u,v)) if(u) {
            u=bel[u];
            if(vis[u]==cnt) return u;
            vis[u]=cnt,u=pre[mate[u]];
        }
    }

    void mark(int u,int v,int p) {
        while(bel[u]!=p) {
            tag[bel[u]]=tag[bel[mate[u]]]=1;
            pre[u]=v,v=mate[u],u=pre[v];
        }
    }

    bool bfs(int s) {
        queue<int> q;
        for(int i=1;i<=n;i++) pre[i]=ins[i]=0,bel[i]=i;
        q.push(s),ins[s]=1;
        while(!q.empty()) {
            int p=q.front();
            q.pop();
            for(int to:g[p]) {
                if(bel[p]==bel[to]||mate[p]==to) continue;
                if(to==s||(mate[to]&&pre[mate[to]])) {
                    int x=lca(p,to);
                    fill(tag+1,tag+n+1,0),mark(p,to,x),mark(to,p,x);
                    for(int i=1;i<=n;i++) if(tag[bel[i]]) {
                        bel[i]=x;
                        if(!ins[i]) ins[i]=1,q.push(i);
                    }
                } else if(!pre[to]) {
                    pre[to]=p;
                    if(!mate[to]) {
                        while(to) {
                            int x=pre[to],y=mate[x];
                            mate[x]=to,mate[to]=x,to=y;
                        }
                        return 1;
                    }
                    to=mate[to],ins[to]=1,q.push(to);
                }
            }
        }
        return 0;
    }

public:
    int mate[N];

    void init(int m) {
        n=m;
        for(int i=1;i<=n;i++) g[i].clear();
    }

    void add(int u,int v) { if(u!=v) g[u].push_back(v),g[v].push_back(u); }

    int solve() {
        cnt=pre[0]=0,fill(vis+1,vis+n+1,0),fill(mate,mate+n+1,0);
        int ans=0;
        for(int i=1;i<=n;i++) if(!mate[i]) ans+=bfs(i);
        return ans;
    }
};
