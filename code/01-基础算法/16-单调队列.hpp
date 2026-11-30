// 单调队列
// 优先级 A
// ans[i] 是以 i 为右端点的长度 k 的窗口最小值。
int ans[N];

void solve(int n,int k,const int a[]) {
    vector<int> q(n+1);
    int l=1,r=0;
    for(int i=1;i<=n;i++) {
        while(l<=r&&q[l]<=i-k) ++l;
        while(l<=r&&a[q[r]]>=a[i]) --r;
        q[++r]=i;
        if(i>=k) ans[i]=a[q[l]];
    }
}
