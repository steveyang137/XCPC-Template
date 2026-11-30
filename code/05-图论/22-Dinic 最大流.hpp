// Dinic 最大流
// 优先级 S*
// 适用 有向容量网络求最大流，也可把最小割或二分图匹配建成这样的网络。
// 用法 Dinic 对象 init(n)，add(u,v,cap) 加边，solve(s,t) 后可用 flow(id) 查指定正向边流量。
// 反边编号 id^1，M 包含正反边。流量与总流须在 有符号 64 位 范围内。
class Dinic {
    struct Edge { int to,nxt; int cap; } e[M];
    int head[N],dep[N],cur[N],n,cnt;

    bool bfs(int s,int t) {
        fill(dep+1,dep+n+1,0);
        queue<int> q;
        dep[s]=1,q.push(s);
        while(!q.empty()) {
            int p=q.front();
            q.pop();
            for(int i=head[p];i;i=e[i].nxt) {
                int to=e[i].to;
                if(e[i].cap&&!dep[to]) dep[to]=dep[p]+1,q.push(to);
            }
        }
        return dep[t];
    }

    int dfs(int p,int t,int lim) {
        if(p==t) return lim;
        int ans=0;
        for(int &i=cur[p];i;i=e[i].nxt) {
            auto &[to,nxt,cap]=e[i];
            if(!cap||dep[to]!=dep[p]+1) continue;
            int f=dfs(to,t,min(cap,lim-ans));
            cap-=f,e[i^1].cap+=f,ans+=f;
            if(ans==lim) break;
        }
        return ans;
    }

public:
    void init(int m) { n=m,cnt=1,fill(head+1,head+n+1,0); }

    int add(int p,int to,int w) {
        e[++cnt]={to,head[p],w},head[p]=cnt;
        e[++cnt]={p,head[to],0},head[to]=cnt;
        return cnt^1;
    }

    int flow(int id) { return e[id^1].cap; }
    void disable(int id) { e[id].cap=e[id^1].cap=0; }

    int solve(int s,int t,int lim=LLONG_MAX) {
        if(s==t) return 0;
        int ans=0;
        while(ans<lim&&bfs(s,t)) {
            copy(head+1,head+n+1,cur+1);
            ans+=dfs(s,t,lim-ans);
        }
        return ans;
    }
};
