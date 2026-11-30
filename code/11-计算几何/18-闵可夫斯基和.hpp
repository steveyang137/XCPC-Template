// 闵可夫斯基和
// 优先级 A
// 适用 求两个凸集的点向量和所成的凸集，适用于凸多边形平移几何。
// 用法 各求逆时针凸包再 solve(a,b)，返回点序可以继续用于求面积和点定位。
// 共用 P、cross。输入为逆时针凸包，保留顶点而省去共线中间点。
vector<P> solve(vector<P> a,vector<P> b) {
    if(a.empty()||b.empty()) return {};
    auto cmp=[](P x,P y) { return x.y!=y.y?x.y<y.y:x.x<y.x; };
    rotate(a.begin(),min_element(a.begin(),a.end(),cmp),a.end());
    rotate(b.begin(),min_element(b.begin(),b.end(),cmp),b.end());
    int n=a.size(),m=b.size();
    if(n==1) {
        for(P &p:b) p=p+a[0];
        return b;
    }
    if(m==1) {
        for(P &p:a) p=p+b[0];
        return a;
    }
    auto less=[](P a,P b) {
        auto half=[](P p) { return p.y<0||(p.y==0&&p.x<0); };
        if(half(a)!=half(b)) return half(a)<half(b);
        return cross(a,b)>0;
    };
    vector<P> ans;
    for(int i=0,j=0;i<n||j<m;) {
        ans.push_back(a[i%n]+b[j%m]);
        if(i==n) { ++j; continue; }
        if(j==m) { ++i; continue; }
        P x=a[(i+1)%n]-a[i],y=b[(j+1)%m]-b[j];
        bool u=less(x,y),v=less(y,x);
        i+=!v,j+=!u;
    }
    return ans;
}
