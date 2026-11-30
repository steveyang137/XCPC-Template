// 二分图匹配
// 优先级 S*
// 左、右侧各自编号，普通增广 O(n*m)。
vector<int> g[N];
int mate[N],vis[N],cnt;

bool dfs(int p) {
    for(int to:g[p]) if(vis[to]!=cnt) {
        vis[to]=cnt;
        if(!mate[to]||dfs(mate[to])) { mate[to]=p; return 1; }
    }
    return 0;
}

int solve(int n,int m) {
    fill(mate+1,mate+m+1,0),fill(vis+1,vis+m+1,0);
    int ans=0;
    for(cnt=1;cnt<=n;cnt++) ans+=dfs(cnt);
    return ans;
}
