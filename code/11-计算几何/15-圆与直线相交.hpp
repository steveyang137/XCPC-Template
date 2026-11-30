// 圆与直线相交
// 优先级 S
// 共用 P、dot、dis2、sgn。直线 a->b 非退化，圆半径 r>=0。
vector<P> intersect(P o,long double r,P a,P b) {
    P v=b-a;
    long double d=dot(v,v);
    P q=a+v*(dot(o-a,v)/d);
    long double h=r*r-dis2(o,q);
    if(sgn(h)<0) return {};
    if(!sgn(h)) return {q};
    v=v*sqrtl(h/d);
    return {q-v,q+v};
}
