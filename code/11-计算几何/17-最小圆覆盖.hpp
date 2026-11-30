// 最小圆覆盖
// 优先级 A
// 适用 求覆盖给定平面点集的最小圆，允许重合或共线点。
// 用法 solve(a) 返回 Circle，o 为圆心，r2 为半径平方，需要半径时开方。
// 共用 P、cross、dot、dis2、eps。随机增量法，期望 O(n)。
struct Circle { P o; long double r2; };

bool out(Circle c,P p) {
    return dis2(c.o,p)>c.r2+eps*max(1.L,c.r2);
}

Circle circle(P a,P b) {
    P p=(a+b)/2;
    return {p,dis2(a,p)};
}

Circle circle(P a,P b,P c) {
    P u=b-a,v=c-a;
    long double d=2*cross(u,v),s=dot(u,u),t=dot(v,v);
    if(!d) {
        // 共线时取最远端点。非共线时保留三个边界点。
        Circle x=circle(a,b),y=circle(a,c),z=circle(b,c);
        if(y.r2>x.r2) x=y;
        return x.r2>z.r2?x:z;
    }
    P p=a+P{(s*v.y-t*u.y)/d,(t*u.x-s*v.x)/d};
    return {p,dis2(a,p)};
}

Circle solve(vector<P> a) {
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    shuffle(a.begin(),a.end(),rng);
    Circle c={{0,0},0};
    for(int i=0;i<(int)a.size();i++) if(!i||out(c,a[i])) {
        c={a[i],0};
        for(int j=0;j<i;j++) if(out(c,a[j])) {
            c=circle(a[i],a[j]);
            for(int k=0;k<j;k++) if(out(c,a[k])) c=circle(a[i],a[j],a[k]);
        }
    }
    return c;
}
