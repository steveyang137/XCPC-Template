// 半平面交
// 优先级 A
// 适用 求多个有向半平面的公共可行区域，也可用于裁剪凸多边形。
// 用法 Line(p,q) 保留有向直线左侧，halfplane(lines,lim) 会额外与 [-lim,lim] 的正方形求交。
// 共用 P、cross、dot、sgn、eps。每条有向直线保留左侧。
// 与 [-lim,lim] 正方形求交；返回逆时针顶点，面积为零时可返回空。
struct Line {
    P p,v;
    long double ang;

    Line(P p,P q):p(p),v((q-p)/hypotl(q.x-p.x,q.y-p.y)) {
        ang=atan2l(v.y,v.x);
        if(ang<0) ang+=2*acosl(-1);
    }

    bool out(P x)const { return cross(v,x-p)<-eps; }
};

P intersect(Line a,Line b) {
    return a.p+a.v*(cross(b.p-a.p,b.v)/cross(a.v,b.v));
}

vector<P> halfplane(vector<Line> a,long double lim) {
    if(lim<=0) return {};
    P p[]={{-lim,-lim},{lim,-lim},{lim,lim},{-lim,lim}};
    for(int i=0;i<4;i++) a.emplace_back(p[i],p[(i+1)%4]);
    sort(a.begin(),a.end(),[](const Line &a,const Line &b) { return a.ang<b.ang; });
    vector<Line> b;
    auto same=[](Line a,Line b) { return !sgn(cross(a.v,b.v))&&dot(a.v,b.v)>0; };
    for(Line x:a) {
        if(b.empty()||!same(b.back(),x)) b.push_back(x);
        else if(x.out(b.back().p)) b.back()=x;
    }
    if(b.size()>1&&same(b.front(),b.back())) {
        if(b.back().out(b.front().p)) b.front()=b.back();
        b.pop_back();
    }
    deque<Line> q;
    for(Line x:b) {
        while(q.size()>1&&x.out(intersect(q[q.size()-2],q.back()))) q.pop_back();
        while(q.size()>1&&x.out(intersect(q[0],q[1]))) q.pop_front();
        if(!q.empty()&&!sgn(cross(q.back().v,x.v))) return {};
        q.push_back(x);
    }
    while(q.size()>2&&q.front().out(intersect(q[q.size()-2],q.back()))) q.pop_back();
    while(q.size()>2&&q.back().out(intersect(q[0],q[1]))) q.pop_front();
    if(q.size()<3||!sgn(cross(q.front().v,q.back().v))) return {};
    vector<P> ans;
    for(int i=0,n=q.size();i<n;i++) ans.push_back(intersect(q[i],q[(i+1)%n]));
    return ans;
}
