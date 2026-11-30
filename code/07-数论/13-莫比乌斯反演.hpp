// 莫比乌斯反演
// 优先级 A*
// mu[1..min(n,m)] 由线性筛得到，统计 gcd(i,j)=1 的有序对。
long long solve(int n,int m,const int mu[]) {
    long long ans=0;
    for(int i=1;i<=min(n,m);i++) ans+=1LL*mu[i]*(n/i)*(m/i);
    return ans;
}
// 如果 g(n)=sum_{d|n} f(d)，则 f(n)=sum_{d|n} mu(d)*g(n/d)。
