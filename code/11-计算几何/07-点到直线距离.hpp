// 点到直线距离
// 优先级 S
// 共用 P、cross。直线由不同的 a、b 定义。
long double dis(P p,P a,P b) {
    return fabsl(cross(a,b,p))/hypotl(a.x-b.x,a.y-b.y);
}
