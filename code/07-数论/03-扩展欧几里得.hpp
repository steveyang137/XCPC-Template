// 扩展欧几里得
// 优先级 S
// a,b 非负，返回 gcd；a*x+b*y=gcd。
int exgcd(int a,int b,int &x,int &y) {
    if(!b) { x=1,y=0; return a; }
    int g=exgcd(b,a%b,y,x);
    y-=(__int128)(a/b)*x;
    return g;
}
