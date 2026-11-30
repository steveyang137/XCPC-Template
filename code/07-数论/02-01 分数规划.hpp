// 01 分数规划
// 优先级 A*
// 适用 恰选 k 项使分子和除以分母和最大，且每项分母为正。
// 用法 分子和分母分别用 1-based 数组，solve(n,k,a,b) 返回近似最优比值。
// 恰选 k 项最大化 sum(a)/sum(b)，所有 b>0，1<=k<=n。
long double solve(int n,int k,const int a[],const int b[]) {
    long double l=INFINITY,r=-INFINITY,d[N];
    for(int i=1;i<=n;i++) {
        long double x=(long double)a[i]/b[i];
        l=min(l,x),r=max(r,x);
    }
    for(int i=0;i<100;i++) {
        long double mid=(l+r)/2;
        for(int j=1;j<=n;j++) d[j]=(long double)a[j]-mid*b[j];
        nth_element(d+1,d+k,d+n+1,greater<>());
        if(accumulate(d+1,d+k+1,0.L)>=0) l=mid;
        else r=mid;
    }
    return l;
}
