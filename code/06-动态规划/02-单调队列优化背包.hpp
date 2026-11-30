// 单调队列优化背包
// 优先级 S
// 容量不超过 m，初始化 dp 全零。加入体积 w>0、价值 v、数量 c 的物品。
long long dp[N],a[N];

void add(int m,int w,long long v,int c) {
    vector<int> q(m+1);
    for(int r=0;r<w&&r<=m;r++) {
        int l=0,h=0;
        for(int x=r,k=0;x<=m;x+=w,k++) {
            long long val=dp[x]-k*v;
            while(l<h&&q[l]<k-c) ++l;
            while(l<h&&a[q[h-1]]<=val) --h;
            q[h++]=k,a[k]=val;
            dp[x]=a[q[l]]+k*v;
        }
    }
}
