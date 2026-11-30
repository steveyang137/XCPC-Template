// 拓扑排序
// 优先级 A
// DAG 返回完整拓扑序。有环时返回的点数小于 n。
vector<int> g[N];
int deg[N];

vector<int> solve(int n) {
    fill(deg+1,deg+n+1,0);
    for(int i=1;i<=n;i++) for(int to:g[i]) ++deg[to];
    queue<int> q;
    for(int i=1;i<=n;i++) if(!deg[i]) q.push(i);
    vector<int> ans;
    while(!q.empty()) {
        int p=q.front();
        q.pop(),ans.push_back(p);
        for(int to:g[p]) if(!--deg[to]) q.push(to);
    }
    return ans;
}
