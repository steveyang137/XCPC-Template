// 单调队列优化背包
// 优先级 S
// 容量不超过 m，初始化 dp 全零。加入体积 w>0、价值 v、数量 c 的物品。
int dp[N];

void add(int m,int w,int v,int c) {
    vector<array<int,2> > q; // {同余组内下标,转移值}
    q.reserve(m/w+1);
    for(int j=0;j<w&&j<=m;j++) {
        q.clear();
        int l=0;
        for(int x=j,k=0;x<=m;x+=w,k++) {
            int val=dp[x]-k*v;
            while(l<(int)q.size()&&q[l][0]<k-c) ++l;
            while(l<(int)q.size()&&q.back()[1]<=val) q.pop_back();
            q.push_back({k,val});
            dp[x]=q[l][1]+k*v;
        }
    }
}
