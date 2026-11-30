// KMP
// 优先级 S
// 返回 s 中所有匹配 t 的起点，0-based，含重叠匹配。
int fail[N];

vector<int> KMP(const string &s,const string &t) {
    int n=s.size(),m=t.size();
    vector<int> ans;
    if(!m) {
        ans.resize(n+1),iota(ans.begin(),ans.end(),0);
        return ans;
    }
    fail[0]=0;
    for(int i=1,j=0;i<m;i++) {
        while(j&&t[i]!=t[j]) j=fail[j-1];
        if(t[i]==t[j]) ++j;
        fail[i]=j;
    }
    for(int i=0,j=0;i<n;i++) {
        while(j&&s[i]!=t[j]) j=fail[j-1];
        if(s[i]==t[j]) ++j;
        if(j==m) ans.push_back(i-m+1),j=fail[j-1];
    }
    return ans;
}
