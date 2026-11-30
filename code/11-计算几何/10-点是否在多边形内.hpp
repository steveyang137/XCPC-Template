// 点是否在多边形内
// 优先级 S
// 适用 简单多边形的点定位，需要区分内、外和边界。
// 用法 将边界点序和查询点给 in(a,p)，返回 0 在外、1 在边界、2 在内。
// 共用 P、cross、dot、sgn。简单多边形，返回 0 外、1 边界、2 内。
int in(const vector<P> &a,P p) {
    bool ans=0;
    for(int i=0,n=a.size();i<n;i++) {
        P u=a[i],v=a[(i+1)%n];
        int w=sgn(cross(u,v,p));
        if(!w&&sgn(dot(p-u,p-v))<=0) return 1;
        if(u.y>v.y) swap(u,v),w=-w;
        if(u.y<=p.y&&p.y<v.y&&w>0) ans^=1;
    }
    return ans?2:0;
}
