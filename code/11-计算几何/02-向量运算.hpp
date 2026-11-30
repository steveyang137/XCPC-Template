// 向量运算
// 优先级 S
// 共用二维点 P。角为弧度。
long double norm(P a) { return hypotl(a.x,a.y); }

P rotate(P a,long double t) {
    long double c=cosl(t),s=sinl(t);
    return {a.x*c-a.y*s,a.x*s+a.y*c};
}

P norm90(P a) { return {-a.y,a.x}; }

P unit(P a) { return a/norm(a); } // 要求非零
