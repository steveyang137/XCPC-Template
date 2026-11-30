// EXCRT
// 优先级 S*
// 适用 同余式的模数可以不互质，还需要识别方程组矛盾。
// 用法 excrt(a) 接收 {余数,模数}，返回 {最小非负解,周期}，空结果表示无解。
// 合并任意正模数，返回 {最小非负解, lcm}；无解返回 nullopt。
optional<pair<int,int> > excrt(const vector<pair<int,int> > &a) {
    int x=0,MODP=1;
    for(auto [r,m]:a) {
        r%=m;
        if(r<0) r+=m;
        int u=MODP%m,v=m,p=1,q=0;
        while(v) {
            int k=u/v;
            u%=v,swap(u,v);
            p-=(__int128)k*q,swap(p,q);
        }
        int d=r-x%m;
        if(d%u) return nullopt;
        int t=m/u,k=(__int128)p*(d/u)%t;
        if(k<0) k+=t;
        if((__int128)MODP*t>LLONG_MAX) throw overflow_error("EXCRT");
        x+=MODP*k,MODP*=t;
    }
    return pair{x,MODP};
}
