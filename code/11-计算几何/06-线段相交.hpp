// 线段相交
// 优先级 S
// 适用 判断闭线段是否相交，含端点接触和共线重叠。
// 用法 intersect(a,b,c,d) 判相交，on(a,b,p) 判 p 是否在线段 ab 上。
// 共用 P、cross、dot、sgn。包含端点相交与共线重叠。
bool on(P a,P b,P p) {
    return !sgn(cross(a,b,p))&&sgn(dot(p-a,p-b))<=0;
}

bool intersect(P a,P b,P c,P d) {
    int x=sgn(cross(a,b,c)),y=sgn(cross(a,b,d));
    int u=sgn(cross(c,d,a)),v=sgn(cross(c,d,b));
    if(x*y<0&&u*v<0) return 1;
    return on(a,b,c)||on(a,b,d)||on(c,d,a)||on(c,d,b);
}
