// Dijkstra
// 优先级 S
// 非负边权，有限距离须小于 INF；g[p] 的元素为 {to,w}。
vector<array<long long,2> > g[N];
long long dis[N];

void dij(int n,int s) {
    fill(dis+1,dis+n+1,INF);
    priority_queue<array<long long,2>,vector<array<long long,2> >,greater<array<long long,2> > > pq;
    dis[s]=0,pq.push({0,s});
    while(!pq.empty()) {
        auto [d,p]=pq.top();
        pq.pop();
        if(d!=dis[p]) continue;
        for(auto [to,w]:g[p]) {
            if(w>=INF-d||dis[to]<=d+w) continue;
            dis[to]=d+w,pq.push({dis[to],to});
        }
    }
}
