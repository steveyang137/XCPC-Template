// 最小表示法
// 优先级 S*
// 适用 字符串的循环位移视为等价，要选统一的字典序最小表示。
// 用法 k=solve(s) 给 0-based 起点，最小表示为 s.substr(k)+s.substr(0,k)。
// 返回字典序最小循环移位的 0-based 起点。空串返回 0。
int solve(const string &s) {
    int n=s.size(),i=0,j=1,k=0;
    while(i<n&&j<n&&k<n) {
        auto x=(unsigned char)s[(i+k)%n],y=(unsigned char)s[(j+k)%n];
        if(x==y) { ++k; continue; }
        if(x>y) i+=k+1;
        else j+=k+1;
        if(i==j) ++j;
        k=0;
    }
    return min(i,j);
}
