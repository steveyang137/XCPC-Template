// 多边形面积
// 优先级 S
// 共用 P、cross；多边形顶点按顺序给出，无需重复首点。
long double area(const vector<P> &a) {
    long double ans=0;
    for(int i=1;i+1<(int)a.size();i++) ans+=cross(a[0],a[i],a[i+1]);
    return fabsl(ans)/2;
}
