// 向量运算
// 优先级 S
// 适用 求向量长度、旋转方向、法向量或单位方向。
// 用法 norm(a) 求长度，rotate(a,t) 按弧度转，norm90(a) 给左法向量，unit(a) 要求 a 非零。
// 共用二维点 P。角为弧度。
long double norm(P a) { return hypotl(a.x,a.y); }

P rotate(P a,long double t) {
    long double c=cosl(t),s=sinl(t);
    return {a.x*c-a.y*s,a.x*s+a.y*c};
}

P norm90(P a) { return {-a.y,a.x}; }

P unit(P a) { return a/norm(a); } // 要求非零
