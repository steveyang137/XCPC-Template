// 数论分块
// 优先级 S
// 枚举 [1,n] 中 floor(n/i) 相同的最大区间，f(l,r,q)。
template<class F>
void solve(long long n,F f) {
    for(long long l=1,r;l<=n;l=r+1) {
        long long q=n/l;
        r=n/q,f(l,r,q);
        if(r==n) break;
    }
}
