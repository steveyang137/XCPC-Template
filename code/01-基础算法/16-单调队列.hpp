// 单调队列
// 优先级 A
// 1<=k<=n，ans[i] 是以 i 为右端点的窗口最小值。
int ans[N];

void solve(int n,int k,const int a[]) {
    vector<int> q;
    q.reserve(n);
    int l=0;
    for(int i=1;i<=n;i++) {
        while(l<(int)q.size()&&q[l]<=i-k) ++l;
        while(l<(int)q.size()&&a[q.back()]>=a[i]) q.pop_back();
        q.push_back(i);
        if(i>=k) ans[i]=a[q[l]];
    }
}
