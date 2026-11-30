// 普通莫队
// 优先级 A*
// 适用 静态序列的离线区间询问，移动左右端点时能快速更新答案。
// 用法 离散化 a[1..n]，用 {l,r,id} 填 q[1..m]，调用 solve(n,m,a,q) 后读 ans[id]。
// 离线区间不同值个数；a 已离散化，询问编号从 1 开始。
struct Q { int l,r,id; };
int cnt[N],ans[M];

void solve(int n,int m,const int a[],Q q[]) {
    int b=max(1LL,(int)sqrt(n));
    sort(q+1,q+m+1,[&](Q x,Q y) {
        int u=(x.l-1)/b,v=(y.l-1)/b;
        if(u!=v) return u<v;
        return u&1?x.r>y.r:x.r<y.r;
    });
    fill(cnt,cnt+N,0);
    int l=1,r=0,cur=0;
    auto add=[&](int i) { cur+=++cnt[a[i]]==1; };
    auto del=[&](int i) { cur-=--cnt[a[i]]==0; };
    for(int i=1;i<=m;i++) {
        auto [x,y,id]=q[i];
        while(l>x) add(--l);
        while(r<y) add(++r);
        while(l<x) del(l++);
        while(r>y) del(r--);
        ans[id]=cur;
    }
}
