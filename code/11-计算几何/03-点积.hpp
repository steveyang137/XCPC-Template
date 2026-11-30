// 点积
// 优先级 S
// 适用 判断夹角、算投影或比较点距。
// 用法 dot(a,b) 求内积，dis2(a,b) 求距离平方，比较远近可直接用平方。
// 共用二维点 P。
long double dot(P a,P b) { return a.x*b.x+a.y*b.y; }

long double dis2(P a,P b) { return dot(a-b,a-b); }
