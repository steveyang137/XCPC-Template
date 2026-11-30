// 莫比乌斯反演
// 优先级 A*
// 适用 从因子或倍数的累计量反演，常用于统计最大公约数恰为某值的点对。
// 用法 线性筛得到 mu 后 solve(n,m,mu) 数互质有序对。gcd 恰为 d 时先把两上界向下除以 d。
// mu[1..min(n,m)] 由线性筛得到，统计 gcd(i,j)=1 的有序对。
int solve(int n,int m,const int mu[]) {
    int ans=0;
    for(int i=1;i<=min(n,m);i++) ans+=1LL*mu[i]*(n/i)*(m/i);
    return ans;
}
// 如果 g(n)=sum_{d|n} f(d)，则 f(n)=sum_{d|n} mu(d)*g(n/d)。
