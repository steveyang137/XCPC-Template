// 最小费用最大流
// 优先级 S*
// 适用 容量网络需要先最大化流量再最小化费用，或指定一个流量上限。
// 用法 init(n) 后 add(u,v,cap,w)，solve(s,t,lim) 返回 {流量,费用}。初始残量网络不得有负环。
// SPFA 最短增广路。初始残量网络不得有负环，费用乘积和须可表示。
class MCMF {
    struct Edge { int to,nxt; int cap,w; } e[M];
    int head[N],pre[N],n,cnt;
    int dis[N];
    bool ins[N];

    bool spfa(int s,int t) {
        fill(dis+1,dis+n+1,LLONG_MAX),fill(ins+1,ins+n+1,0);
        queue<int> q;
        dis[s]=0,ins[s]=1,q.push(s);
        while(!q.empty()) {
            int p=q.front();
            q.pop(),ins[p]=0;
            for(int i=head[p];i;i=e[i].nxt) {
                auto [to,nxt,cap,w]=e[i];
                if(!cap||dis[to]<=dis[p]+w) continue;
                dis[to]=dis[p]+w,pre[to]=i;
                if(!ins[to]) ins[to]=1,q.push(to);
            }
        }
        return dis[t]!=LLONG_MAX;
    }

public:
    void init(int m) { n=m,cnt=1,fill(head+1,head+n+1,0); }

    void add(int p,int to,int cap,int w) {
        e[++cnt]={to,head[p],cap,w},head[p]=cnt;
        e[++cnt]={p,head[to],0,-w},head[to]=cnt;
    }

    pair<int,int> solve(int s,int t,int lim=LLONG_MAX) {
        if(s==t) return {0,0};
        int flow=0,cost=0;
        while(flow<lim&&spfa(s,t)) {
            int f=lim-flow;
            for(int to=t;to!=s;to=e[pre[to]^1].to) f=min(f,e[pre[to]].cap);
            for(int to=t;to!=s;to=e[pre[to]^1].to) e[pre[to]].cap-=f,e[pre[to]^1].cap+=f;
            flow+=f,cost+=f*dis[t];
        }
        return {flow,cost};
    }
};
