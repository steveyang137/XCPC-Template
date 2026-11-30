// 点到直线距离
// 优先级 S
// 适用 求点到无限延伸直线的垂直距离。
// 用法 直线上选两个不同点 a、b，dis(p,a,b) 得实际距离。
// 共用 P、cross。直线由不同的 a、b 定义。
long double dis(P p,P a,P b) {
    return fabsl(cross(a,b,p))/hypotl(a.x-b.x,a.y-b.y);
}
