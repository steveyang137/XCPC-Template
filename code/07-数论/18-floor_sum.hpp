// floor_sum
// 优先级 A*
// 适用 统计线性函数的整除和，例如格点计数中的下取整和。
// 用法 floor_sum(n,m,a,b) 求 i=0..n-1 的下取整和，要求 m>0。结果类型是 __int128。
// sum_{0<=i<n} floor((a*i+b)/m)，n>=0，m>0，允许 a、b 为负。
__int128 floor_sum(int n,int m,int a,int b) {
    using I=__int128_t;
    I k=n,p=m,x=a,y=b,ans=0;
    for(;;) {
        I u=(x%p+p)%p,v=(y%p+p)%p;
        ans+=(x-u)/p*k*(k-1)/2+(y-v)/p*k;
        x=u,y=v;
        I t=x*k+y;
        if(t<p) return ans;
        k=t/p,y=t%p,swap(x,p);
    }
}
