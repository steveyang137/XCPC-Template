// 线性同余方程
// 优先级 S
// a*x=b (mod m)，m>0。返回最小非负解及所有解之间的步长。
optional<pair<int,int> > solve(int a,int b,int m) {
    a%=m;
    if(a<0) a+=m;
    int x=1,y=0,u=a,v=m;
    while(v) {
        int q=u/v;
        u%=v,swap(u,v);
        x-=(__int128)q*y,swap(x,y);
    }
    if(b%u) return nullopt;
    m/=u;
    int r=(__int128)x*(b/u)%m;
    if(r<0) r+=m;
    return pair{r,m};
}
