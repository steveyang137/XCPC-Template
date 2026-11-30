// 直线相交
// 优先级 S
// 共用 P、cross、sgn。两条直线均由两个不同点给出。
optional<P> intersect(P a,P b,P c,P d) {
    P u=b-a,v=d-c;
    long double w=cross(u,v);
    if(!sgn(w)) return nullopt; // 平行或重合
    return a+u*(cross(c-a,v)/w);
}
