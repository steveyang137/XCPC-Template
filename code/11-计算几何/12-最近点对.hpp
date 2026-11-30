// 最近点对
// 优先级 A
// 共用 P、dis2。返回最小距离平方，少于两点返回无穷。
P tmp[N],q[N];

long double solve(P a[],int l,int r) {
    if(l>=r) return INFINITY;
    int mid=l+(r-l)/2;
    long double x=a[mid].x;
    long double d=min(solve(a,l,mid),solve(a,mid+1,r));
    auto cmp=[](P a,P b) { return a.y<b.y; };
    merge(a+l,a+mid+1,a+mid+1,a+r+1,tmp+l,cmp);
    copy(tmp+l,tmp+r+1,a+l);
    int cnt=0;
    for(int i=l;i<=r;i++) {
        long double dx=a[i].x-x;
        if(dx*dx>=d) continue;
        for(int j=cnt-1;j>=0;j--) {
            long double dy=a[i].y-q[j].y;
            if(dy*dy>=d) break;
            d=min(d,dis2(a[i],q[j]));
        }
        q[cnt++]=a[i];
    }
    return d;
}

long double solve(P a[],int n) {
    sort(a+1,a+n+1);
    return solve(a,1,n); // 排序后原数组会按 y 重排
}
