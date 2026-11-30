// 欧拉函数
// 优先级 A
// 单点欧拉函数，n>=1，O(sqrt(n))。
long long phi(long long n) {
    long long ans=n;
    for(long long i=2;i<=n/i;i++) if(n%i==0) {
        ans=ans/i*(i-1);
        do n/=i; while(n%i==0);
    }
    if(n>1) ans=ans/n*(n-1);
    return ans;
}
