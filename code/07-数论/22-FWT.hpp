// FWT
// 优先级 A*
// 适用 按下标的 OR、AND 或 XOR 关系做卷积。
// 用法 两个数组补到相同的二次幂长度并取模，用同一 op 正变换，逐项相乘取模再逆变换。
// 长度为 2 的幂。op=0/1/2 分别是 OR/AND/XOR；输入已取模。
constexpr int MODP=998244353;

void fwt(vector<int> &a,int op,bool inv) {
    int n=a.size();
    for(int l=1;l<n;l*=2)
        for(int i=0;i<n;i+=l*2) for(int j=0;j<l;j++) {
            auto &x=a[i+j],&y=a[i+j+l];
            if(op==0) y=(y+(inv?MODP-x:x))%MODP;
            else if(op==1) x=(x+(inv?MODP-y:y))%MODP;
            else {
                int u=(x+y)%MODP,v=(x-y+MODP)%MODP;
                x=inv?u*((MODP+1)/2)%MODP:u;
                y=inv?v*((MODP+1)/2)%MODP:v;
            }
        }
}
// 卷积：两数组正变换，对位相乘取模，再逆变换。
