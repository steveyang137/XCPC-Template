// 多边形面积
// 优先级 S
// 适用 已知简单多边形的边界点序，要求面积。
// 用法 按顺或逆时针装入 vector<P>，area(a) 返回非负面积，首点无需重复。
// 共用 P、cross；多边形顶点按顺序给出，无需重复首点。
long double area(const vector<P> &a) {
    long double ans=0;
    for(int i=1;i+1<(int)a.size();i++) ans+=cross(a[0],a[i],a[i+1]);
    return fabsl(ans)/2;
}
