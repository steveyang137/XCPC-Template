// 圆与圆相交
// 优先级 S
// 适用 求两个圆周的交点，包含内切、外切和圆重合。
// 用法 intersect(a,r,b,s,ans) 写入交点并返回个数，无穷多交点返回 -1。
// 共用 P、sgn。返回交点个数，-1 表示两圆重合且有无穷交点。
int intersect(P a,long double r,P b,long double s,vector<P> &ans) {
    ans.clear();
    P v=b-a;
    long double d=hypotl(v.x,v.y);
    if(!sgn(d)) {
        if(sgn(r-s)) return 0;
        if(!sgn(r)) { ans.push_back(a); return 1; }
        return -1;
    }
    if(sgn(d-r-s)>0||sgn(d-fabsl(r-s))<0) return 0;
    long double x=(d*d+(r-s)*(r+s))/(2*d),h=r*r-x*x;
    P q=a+v*(x/d);
    if(sgn(h)<=0) { ans.push_back(q); return 1; }
    v=P{-v.y,v.x}*(sqrtl(h)/d);
    ans={q-v,q+v};
    return 2;
}
