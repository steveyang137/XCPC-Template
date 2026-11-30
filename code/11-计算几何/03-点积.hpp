// 点积
// 优先级 S
// 共用二维点 P。
long double dot(P a,P b) { return a.x*b.x+a.y*b.y; }

long double dis2(P a,P b) { return dot(a-b,a-b); }
