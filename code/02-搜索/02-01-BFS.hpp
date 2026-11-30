// 01-BFS
// 优先级 S
// 边权仅为 0、1；INF 大于最大可能距离。
vector<array<int,2> > g[N];
int dis[N];

void bfs(int n,int s) {
    fill(dis+1,dis+n+1,INF);
    deque<array<int,2> > q;
    dis[s]=0,q.push_back({s,0});
    while(!q.empty()) {
        auto [p,d]=q.front();
        q.pop_front();
        if(d!=dis[p]) continue;
        for(auto [to,w]:g[p]) {
            if(dis[to]<=d+w) continue;
            dis[to]=d+w;
            if(w) q.push_back({to,dis[to]});
            else q.push_front({to,dis[to]});
        }
    }
}
