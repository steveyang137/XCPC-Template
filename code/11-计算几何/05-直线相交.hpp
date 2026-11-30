// 直线相交
// 优先级 S
// 适用 求两条非退化且无限延伸的直线的唯一交点。
// 用法 每条直线给两个不同点，intersect(a,b,c,d) 返回交点，平行或重合返回 nullopt。
// 共用 P、cross、sgn。两条直线均由两个不同点给出。
optional<P> intersect(P a,P b,P c,P d) {
    P u=b-a,v=d-c;
    long double w=cross(u,v);
    if(!sgn(w)) return nullopt; // 平行或重合
    return a+u*(cross(c-a,v)/w);
}
