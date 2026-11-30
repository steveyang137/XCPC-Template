// 类欧几里得
// 优先级 A*
// 适用 除了下取整和，还需下标加权和与平方和。
// 用法 n,a,b 非负且 m>0 时，solve(n,m,a,b) 返回 {和,下标加权和,平方和}。
// q[i]=floor((a*i+b)/m)，0<=i<n，a,b,n>=0，m>0。
// 返回 sum(q)、sum(i*q)、sum(q*q)。保证中间乘积可放入 __int128。
using I=__int128_t;
struct Ans { I f,g,h; };

Ans solve(I n,I m,I a,I b) {
    if(!n) return {};
    I x=a/m,y=b/m;
    a%=m,b%=m;
    I s=n*(n-1)/2,t=s*(2*n-1)/3,k=(a*(n-1)+b)/m;
    Ans u{};
    if(k) {
        auto [f,g,h]=solve(k,a,m,m-b+a-1);
        u={n*k-f,s*k-(h-f)/2,n*k*k-2*g-f};
    }
    auto [f,g,h]=u;
    return {f+x*s+y*n,g+x*t+y*s,h+2*x*g+2*y*f+x*x*t+2*x*y*s+y*y*n};
}
