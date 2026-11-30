// 叉积
// 优先级 S
// 适用 判断三点方向、平行或共线，也可计算有向面积。
// 用法 cross(u,v) 求向量叉积，cross(a,b,c)>0 表示 c 在有向直线 a 到 b 的左侧。
// 共用二维点 P。正值表示 a 到 b 逆时针。
long double cross(P a,P b) { return a.x*b.y-a.y*b.x; }

long double cross(P a,P b,P c) { return cross(b-a,c-a); }
