// 树上背包
// 优先级 A
// 适用 恰选 k 个点，选点必须选其祖先，求最大点权和。
// 用法 无向边两端均加进 g，填 a 后调用 solve(root,k)，要求 0<=k<M。
// 森林可接一个零权虚根，再求 k+1 个点。NEG 表示无解。
// DP 表占 O(N*M) 空间，多测先清空旧边。
vector<int> g[N];
int a[N],siz[N],dp[N][M];
const int NEG=numeric_limits<int>::lowest();

void dfs(int p,int fat,int k) {
    siz[p]=1;
    fill(dp[p],dp[p]+k+1,NEG);
    dp[p][0]=0;
    if(k) dp[p][1]=a[p];
    for(int to:g[p]) {
        if(to==fat) continue;
        dfs(to,p,k);
        // i>=1 保证已选 p。倒序更新，避免重复合并同一棵子树。
        for(int i=min(siz[p],k);i>=1;i--) {
            if(dp[p][i]==NEG) continue;
            for(int j=1;j<=siz[to]&&i+j<=k;j++) {
                if(dp[to][j]==NEG) continue;
                dp[p][i+j]=max(dp[p][i+j],dp[p][i]+dp[to][j]);
            }
        }
        siz[p]+=siz[to];
    }
}

int solve(int root,int k) {
    dfs(root,0,k);
    return dp[root][k];
}
