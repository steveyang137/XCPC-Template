// 扩展欧几里得
// 优先级 S
// a,b 非负，返回 gcd；a*x+b*y=gcd。
long long exgcd(long long a,long long b,long long &x,long long &y) {
    if(!b) { x=1,y=0; return a; }
    long long g=exgcd(b,a%b,y,x);
    y-=(__int128)(a/b)*x;
    return g;
}
