// 树的重心
// 优先级 A
// 返回树的所有重心，n 为连通树的点数。
vector<int> g[N],ans;
int siz[N];

void dfs(int p,int fat,int n) {
    siz[p]=1;
    int mx=0;
    for(int to:g[p]) if(to!=fat) {
        dfs(to,p,n),siz[p]+=siz[to],mx=max(mx,siz[to]);
    }
    if(max(mx,n-siz[p])<=n/2) ans.push_back(p);
}

vector<int> solve(int n) {
    ans.clear();
    dfs(1,0,n);
    return ans;
}
