// Manacher
// 优先级 S*
// 适用 静态串要计算各中心回文半径，或求最长回文子串。
// 用法 manacher(s) 后奇中心长度为 2*odd[i]-1，偶中心长 2*even[i]，中心下标从 0 开始。
// 0-based。odd[i] 含中心，even[i] 的中心位于 i-1 与 i 之间。
int odd[N],even[N];

void manacher(const string &s) {
    int n=s.size();
    for(int i=0,l=0,r=-1;i<n;i++) {
        int k=i>r?1:min(odd[l+r-i],r-i+1);
        while(i-k>=0&&i+k<n&&s[i-k]==s[i+k]) ++k;
        odd[i]=k;
        if(i+k-1>r) l=i-k+1,r=i+k-1;
    }
    for(int i=0,l=0,r=-1;i<n;i++) {
        int k=i>r?0:min(even[l+r-i+1],r-i+1);
        while(i-k-1>=0&&i+k<n&&s[i-k-1]==s[i+k]) ++k;
        even[i]=k;
        if(i+k-1>r) l=i-k,r=i+k-1;
    }
}
