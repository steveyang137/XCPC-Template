// 旋转卡壳
// 优先级 S
// 适用 平面点集求最远点对，可先去掉凸包内部的点。
// 用法 先 hull(a)，再把逆时针凸包给 diameter，得到最远距离的平方。
// 共用 P、cross、dis2。严格逆时针凸包，返回直径平方。
long double diameter(const vector<P> &a) {
    int n=a.size(),j=1;
    if(n<2) return 0;
    if(n==2) return dis2(a[0],a[1]);
    long double ans=0;
    for(int i=0;i<n;i++) {
        int k=(i+1)%n;
        auto h=[&](int j) { return cross(a[i],a[k],a[j]); };
        while(h((j+1)%n)>h(j)) j=(j+1)%n;
        ans=max({ans,dis2(a[i],a[j]),dis2(a[k],a[j]),
            dis2(a[i],a[(j+1)%n]),dis2(a[k],a[(j+1)%n])});
    }
    return ans;
}
