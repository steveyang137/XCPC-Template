// Z 函数（扩展 KMP）
// 优先级 S*
// 适用 需要模式串各后缀的 Z 值，或文本每个后缀和模式的最长公共前缀。
// 用法 build(t) 填 z，solve(s,t) 额外填 ex。ex[i]==t.size() 表示从 i 开始完整匹配。
// 0-based。z[0]=|t|，ex[i] 为 s[i..] 和 t 的最长公共前缀。
int z[N],ex[N];

void build(const string &t) {
    int m=t.size();
    z[0]=m;
    for(int i=1,l=0,r=0;i<m;i++) {
        int k=i<r?min(r-i,z[i-l]):0;
        while(i+k<m&&t[i+k]==t[k]) ++k;
        z[i]=k;
        if(i+k>r) l=i,r=i+k;
    }
}

void solve(const string &s,const string &t) {
    build(t);
    int n=s.size(),m=t.size();
    for(int i=0,l=0,r=0;i<n;i++) {
        int k=i<r?min(r-i,z[i-l]):0;
        while(k<m&&i+k<n&&s[i+k]==t[k]) ++k;
        ex[i]=k;
        if(i+k>r) l=i,r=i+k;
    }
}
