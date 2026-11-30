// FFT
// 优先级 S*
// 适用 普通卷积，输入为整数且结果与规模允许浮点舍入。
// 用法 solve(a,b) 返回 0-based 卷积系数。大系数需估算误差，也可改用模卷积。
// 非空序列卷积，结果取整。系数很大或需严格模运算时用 NTT。
using C=complex<long double>;

void fft(vector<C> &a,bool inv) {
    int n=a.size();
    for(int i=1,j=0;i<n;i++) {
        int k=n/2;
        for(;j&k;k>>=1) j^=k;
        j^=k;
        if(i<j) swap(a[i],a[j]);
    }
    for(int l=1;l<n;l*=2) {
        long double t=acosl(-1)/l*(inv?-1:1);
        C wn={cosl(t),sinl(t)};
        for(int i=0;i<n;i+=l*2) {
            C w=1;
            for(int j=0;j<l;j++,w*=wn) {
                C x=a[i+j],y=a[i+j+l]*w;
                a[i+j]=x+y,a[i+j+l]=x-y;
            }
        }
    }
    if(inv) for(C &x:a) x/=n;
}

vector<int> solve(const vector<int> &a,const vector<int> &b) {
    if(a.empty()||b.empty()) return {};
    int m=a.size()+b.size()-1,n=1;
    while(n<m) n*=2;
    vector<C> x(n),y(n);
    copy(a.begin(),a.end(),x.begin()),copy(b.begin(),b.end(),y.begin());
    fft(x,0),fft(y,0);
    for(int i=0;i<n;i++) x[i]*=y[i];
    fft(x,1);
    vector<int> ans(m);
    for(int i=0;i<m;i++) ans[i]=llroundl(x[i].real());
    return ans;
}
