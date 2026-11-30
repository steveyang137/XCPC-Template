// 叉积
// 优先级 S
// 共用二维点 P。正值表示 a 到 b 逆时针。
long double cross(P a,P b) { return a.x*b.y-a.y*b.x; }

long double cross(P a,P b,P c) { return cross(b-a,c-a); }
