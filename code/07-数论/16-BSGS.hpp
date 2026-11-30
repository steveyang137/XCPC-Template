// BSGS
// 优先级 A*
// 适用 底数与正模数互质的离散对数问题，空间能容纳平方根级哈希表。
// 用法 bsgs(a,b,m) 返回满足 a^x=b (mod m) 的最小非负 x，无解返回 -1。
// gcd(a,m)=1，m>0。求最小 x>=0 使 a^x=b (mod m)，无解返回 -1。
int inv(int a,int m) {
    int u=a,v=m,x=1,y=0;
    while(v) {
        int q=u/v;
        u%=v,swap(u,v);
        x-=(__int128)q*y,swap(x,y);
    }
    return x<0?x+m:x;
}

int bsgs(int a,int b,int m) {
    if(m==1) return 0;
    a%=m,b%=m;
    if(a<0) a+=m;
    if(b<0) b+=m;
    if(b==1) return 0;
    int k=sqrtl(m)+1,x=1;
    unordered_map<int,int> mp;
    for(int i=0;i<k;i++) {
        mp.emplace(x,i);
        x=(__int128)x*a%m;
    }
    int v=inv(x,m);
    for(int i=0;i<=m/k;i++,b=(__int128)b*v%m) {
        auto it=mp.find(b);
        if(it!=mp.end()) return i*k+it->second;
    }
    return -1;
}
