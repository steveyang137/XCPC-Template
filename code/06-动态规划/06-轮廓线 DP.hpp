// 轮廓线 DP
// 优先级 B*
// 适用 棋盘一维短，铺骨牌时只需记录轮廓上哪些格子已被占用。
// 用法 用 0-based vector<string> 表示棋盘，'#' 是障碍。solve(g) 得完整覆盖的方案数。
// 0-based 棋盘，'#' 为障碍。统计 1x2 骨牌覆盖方案，列数应小。
int solve(const vector<string> &g) {
    if(g.empty()) return 1;
    int n=g.size(),m=g[0].size(),s=1LL<<m;
    vector<int> dp(s),nd(s);
    dp[0]=1;
    for(int i=0;i<n;i++) for(int j=0;j<m;j++) {
        fill(nd.begin(),nd.end(),0);
        int b=1LL<<j;
        for(int k=0;k<s;k++) if(dp[k]) {
            if(g[i][j]=='#') {
                if(!(k&b)) nd[k]+=dp[k];
            } else if(k&b) nd[k^b]+=dp[k];
            else {
                if(i+1<n&&g[i+1][j]!='#') nd[k|b]+=dp[k];
                if(j+1<m&&g[i][j+1]!='#'&&!(k&(b<<1))) nd[k|(b<<1)]+=dp[k];
            }
        }
        dp.swap(nd);
    }
    return dp[0];
}
