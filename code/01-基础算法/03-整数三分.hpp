// 整数三分
// 优先级 A
// 在闭区间求严格离散凸函数的最小值位置，最小值处允许并列。
template<class F>
int ternary(int l,int r,F f) {
    while((__int128)r-l>3) {
        int d=((__int128)r-l)/3;
        int a=l+d,b=r-d;
        if(f(a)<=f(b)) r=b-1;
        else l=a+1;
    }
    int ans=l;
    while(l<r) {
        ++l;
        if(f(l)<f(ans)) ans=l;
    }
    return ans;
}
