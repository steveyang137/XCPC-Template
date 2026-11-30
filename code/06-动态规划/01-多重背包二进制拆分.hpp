// 多重背包二进制拆分
// 优先级 A
// 容量 m，物品体积正数，至多 c 件。dp 初始全零表示体积不超过 m。
long long dp[N];

void add(int m,int w,long long v,int c) {
    for(long long k=1;c;k*=2) {
        long long t=min(k,(long long)c),x=t*w;
        c-=t;
        if(x>m) continue;
        for(int j=m;j>=x;j--) dp[j]=max(dp[j],dp[j-x]+v*t);
    }
}
