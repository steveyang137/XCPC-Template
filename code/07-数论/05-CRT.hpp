// CRT
// 优先级 S*
// 适用 正模数两两互质，求联立一元同余式的解。
// 用法 把 {余数,模数} 给 crt(a)，返回最小非负解。通解周期是各模数乘积，须能放入有符号 64 位。
// 模数均为正且两两互素，总乘积不超过 LLONG_MAX。
int crt(const vector<pair<int,int> > &a) {
    int MODP=1;
    for(auto [r,m]:a) {
        if((__int128)MODP*m>LLONG_MAX) throw overflow_error("CRT");
        MODP*=m;
    }
    int ans=0;
    for(auto [r,m]:a) {
        int p=MODP/m,u=p%m,v=m,x=1,y=0;
        while(v) {
            int q=u/v;
            u%=v,swap(u,v);
            x-=(__int128)q*y,swap(x,y);
        }
        if(u!=1) throw invalid_argument("CRT");
        int c=(__int128)r*x%m;
        if(c<0) c+=m;
        ans=((__int128)ans+(__int128)c*p)%MODP;
    }
    return ans;
}
