// 多重背包二进制拆分
// 优先级 A
// 容量 m，物品体积正数，至多 c 件。dp 初始全零表示体积不超过 m。
int dp[N];

void add(int m,int w,int v,int c) {
    for(int k=1;c;k*=2) {
        int t=min(k,(int)c),x=t*w;
        c-=t;
        if(x>m) continue;
        for(int j=m;j>=x;j--) dp[j]=max(dp[j],dp[j-x]+v*t);
    }
}
