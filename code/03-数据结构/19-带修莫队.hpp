// 带修莫队
// 优先级 B*
// 适用 区间查询混合单点修改，可以离线按左右端点和修改时间维护。
// 用法 统一离散化初值和新值。u 从 1 按修改顺序填，q.t 填询问前的修改数，solve 后读 ans[id]。
// 带单点修改的区间不同值数。初值、修改值均已离散化。
struct Q { int l,r,t,id; };
struct U { int x,v; };
int cnt[N],ans[M];

void solve(int n,int m,int a[],Q q[],U u[]) {
    int b=max(1LL,(int)pow(n,2.0/3));
    sort(q+1,q+m+1,[&](Q x,Q y) {
        int a=(x.l-1)/b,c=(y.l-1)/b;
        if(a!=c) return a<c;
        a=(x.r-1)/b,c=(y.r-1)/b;
        if(a!=c) return a<c;
        return x.t<y.t;
    });
    fill(cnt,cnt+N,0);
    int l=1,r=0,t=0,cur=0;
    auto add=[&](int i) { cur+=++cnt[a[i]]==1; };
    auto del=[&](int i) { cur-=--cnt[a[i]]==0; };
    auto upd=[&](int id) {
        auto &[x,v]=u[id];
        if(l<=x&&x<=r) del(x);
        swap(a[x],v);
        if(l<=x&&x<=r) add(x);
    };
    for(int i=1;i<=m;i++) {
        auto [x,y,k,id]=q[i];
        while(t<k) upd(++t);
        while(t>k) upd(t--);
        while(l>x) add(--l);
        while(r<y) add(++r);
        while(l<x) del(l++);
        while(r>y) del(r--);
        ans[id]=cur;
    }
    while(t) upd(t--); // 恢复初始数组和修改记录
}
