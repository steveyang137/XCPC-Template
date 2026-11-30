// 点到线段距离
// 优先级 S
// 适用 求点到有限线段的距离，垂足在线段外时取端点。
// 用法 dis(p,a,b) 传入点及线段两端点，可处理 a=b，返回距离本身。
// 共用 P、dot、cross，允许线段退化为一点。
long double dis(P p,P a,P b) {
    P u=b-a;
    if(dot(p-a,u)<=0) return hypotl(p.x-a.x,p.y-a.y);
    if(dot(p-b,u)>=0) return hypotl(p.x-b.x,p.y-b.y);
    return fabsl(cross(u,p-a))/hypotl(u.x,u.y);
}
