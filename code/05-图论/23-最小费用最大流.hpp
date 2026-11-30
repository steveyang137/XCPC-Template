// 最小费用最大流
// 优先级 S*
// SPFA 最短增广路。初始残量网络不得有负环，费用乘积和须可表示。
class MCMF {
    struct Edge { int to,nxt; long long cap,w; } e[M];
    int head[N],pre[N],n,cnt;
    long long dis[N];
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

    void add(int p,int to,long long cap,long long w) {
        e[++cnt]={to,head[p],cap,w},head[p]=cnt;
        e[++cnt]={p,head[to],0,-w},head[to]=cnt;
    }

    pair<long long,long long> solve(int s,int t,long long lim=LLONG_MAX) {
        if(s==t) return {0,0};
        long long flow=0,cost=0;
        while(flow<lim&&spfa(s,t)) {
            long long f=lim-flow;
            for(int to=t;to!=s;to=e[pre[to]^1].to) f=min(f,e[pre[to]].cap);
            for(int to=t;to!=s;to=e[pre[to]^1].to) e[pre[to]].cap-=f,e[pre[to]^1].cap+=f;
            flow+=f,cost+=f*dis[t];
        }
        return {flow,cost};
    }
};
