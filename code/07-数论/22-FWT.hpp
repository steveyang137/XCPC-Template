// FWT
// 优先级 A*
// 长度为 2 的幂。op=0/1/2 分别是 OR/AND/XOR；输入已取模。
constexpr long long MODP=998244353;

void fwt(vector<long long> &a,int op,bool inv) {
    int n=a.size();
    for(int l=1;l<n;l*=2)
        for(int i=0;i<n;i+=l*2) for(int j=0;j<l;j++) {
            auto &x=a[i+j],&y=a[i+j+l];
            if(op==0) y=(y+(inv?MODP-x:x))%MODP;
            else if(op==1) x=(x+(inv?MODP-y:y))%MODP;
            else {
                long long u=(x+y)%MODP,v=(x-y+MODP)%MODP;
                x=inv?u*((MODP+1)/2)%MODP:u;
                y=inv?v*((MODP+1)/2)%MODP:v;
            }
        }
}
// 卷积：两数组正变换，对位相乘取模，再逆变换。
