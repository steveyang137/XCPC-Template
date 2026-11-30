// 斜率优化 DP
// 优先级 A*
// 适用 平方差 DP 能化成直线最小值，查询坐标及插入斜率都单调。
// 用法 填非降的 x[0..n]，solve(n,x,c) 以 dp[0]=0 开始并填 dp[1..n]。
// x[0..n] 非降，dp[i]=min(dp[j]+(x[i]-x[j])^2+c)，j<i。
using I=__int128_t;
struct Line {
    I k,b;
    I get(I x) { return k*x+b; }
} q[N];

int dp[N];

void solve(int n,const int x[],int c) {
    int l=0,r=0;
    auto add=[&](int i) {
        Line t={-2*I(x[i]),I(x[i])*x[i]+dp[i]};
        if(l<r&&q[r-1].k==t.k) {
            if(q[r-1].b<=t.b) return;
            --r;
        }
        while(r-l>=2) {
            Line a=q[r-2],b=q[r-1];
            if((b.b-a.b)*(b.k-t.k)<(t.b-b.b)*(a.k-b.k)) break;
            --r;
        }
        q[r++]=t;
    };
    dp[0]=0,add(0);
    for(int i=1;i<=n;i++) {
        while(r-l>=2&&q[l+1].get(x[i])<=q[l].get(x[i])) ++l;
        dp[i]=q[l].get(x[i])+I(x[i])*x[i]+c;
        add(i);
    }
}
