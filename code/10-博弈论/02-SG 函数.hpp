// SG 函数
// 优先级 S
// 有向无环状态图，g[u] 为所有后继状态。
vector<int> g[N];
int sg[N];

void init(int n) { fill(sg,sg+n+1,-1); }

int dfs(int u) {
    if(sg[u]>=0) return sg[u];
    vector<bool> vis(g[u].size()+1);
    for(int v:g[u]) {
        int x=dfs(v);
        if(x<(int)vis.size()) vis[x]=1;
    }
    int x=0;
    while(vis[x]) ++x;
    return sg[u]=x;
}
// 独立子游戏的 SG 值异或，异或和为 0 时必败。
