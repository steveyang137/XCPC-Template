// 后缀数组 SA
// 优先级 S*
// 适用 静态串要查后缀排名、相邻 LCP 或任意两个后缀的 LCP。
// 用法 build(s) 后读 sa、rk、h。排名 l<r 的后缀 LCP 是 h[l+1..r] 的最小值。
// 字符串 0-based，sa[rk]、rk[pos] 及原串位置均用 1-based。
// h[i]=LCP(sa[i-1],sa[i])，h[1]=0。
int sa[N],rk[N],h[N],x[N],y[N],cnt[N+257];

void build(const string &s) {
    int n=s.size(),m=256;
    fill(cnt,cnt+m+1,0);
    for(int i=1;i<=n;i++) ++cnt[x[i]=(unsigned char)s[i-1]+1];
    for(int i=1;i<=m;i++) cnt[i]+=cnt[i-1];
    for(int i=n;i;i--) sa[cnt[x[i]]--]=i;
    for(int k=1;k<n;k*=2) {
        int p=0;
        for(int i=n-k+1;i<=n;i++) y[++p]=i;
        for(int i=1;i<=n;i++) if(sa[i]>k) y[++p]=sa[i]-k;
        fill(cnt,cnt+m+1,0);
        for(int i=1;i<=n;i++) ++cnt[x[i]];
        for(int i=1;i<=m;i++) cnt[i]+=cnt[i-1];
        for(int i=n;i;i--) sa[cnt[x[y[i]]]--]=y[i];
        copy(x+1,x+n+1,y+1);
        p=0;
        for(int i=1;i<=n;i++) {
            int u=sa[i],v=sa[i-1];
            if(i==1||y[u]!=y[v]||(u+k<=n?y[u+k]:0)!=(v+k<=n?y[v+k]:0)) ++p;
            x[u]=p;
        }
        if(p==n) break;
        m=p;
    }
    for(int i=1;i<=n;i++) rk[sa[i]]=i;
    for(int i=1,k=0;i<=n;i++) {
        int r=rk[i];
        if(r==1) { h[r]=k=0; continue; }
        int j=sa[r-1];
        while(i+k<=n&&j+k<=n&&s[i+k-1]==s[j+k-1]) ++k;
        h[r]=k;
        if(k) --k;
    }
}
