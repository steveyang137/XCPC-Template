// 点到线段距离
// 优先级 S
// 共用 P、dot、cross，允许线段退化为一点。
long double dis(P p,P a,P b) {
    P u=b-a;
    if(dot(p-a,u)<=0) return hypotl(p.x-a.x,p.y-a.y);
    if(dot(p-b,u)>=0) return hypotl(p.x-b.x,p.y-b.y);
    return fabsl(cross(u,p-a))/hypotl(u.x,u.y);
}
