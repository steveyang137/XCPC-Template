// 分治优化 DP
// 优先级 A*
// 适用 固定段数的分组 DP，最优分割点随右端点非降。
// 用法 提供 cost(l,r)，用 solve(n,g,cost) 计算恰分 g 段的最小值，要求 1<=g<=n。
// 恰分 g 段。cost(l,r) 返回区间代价，最优分割点随右端点非降。
int dp[N],pre[N];

template<class F>
void solve(int l,int r,int x,int y,F cost) {
    if(l>r) return;
    int mid=l+(r-l)/2,p=x;
    dp[mid]=LLONG_MAX;
    for(int j=x;j<=y&&j<mid;j++) if(pre[j]!=LLONG_MAX) {
        int v=pre[j]+cost(j+1,mid);
        if(v<dp[mid]) dp[mid]=v,p=j;
    }
    solve(l,mid-1,x,p,cost),solve(mid+1,r,p,y,cost);
}

template<class F>
int solve(int n,int g,F cost) {
    dp[0]=0,fill(dp+1,dp+n+1,LLONG_MAX);
    for(int i=1;i<=g;i++) {
        copy(dp,dp+n+1,pre);
        fill(dp,dp+i,LLONG_MAX);
        solve(i,n,i-1,n-1,cost);
    }
    return dp[n];
}
