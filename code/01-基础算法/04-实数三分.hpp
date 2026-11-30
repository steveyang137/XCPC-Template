// 实数三分
// 优先级 A
// f 在 [l,r] 上单谷，求最小值位置。
template<class F>
long double ternary(long double l,long double r,F f) {
    for(int i=0;i<100;i++) {
        long double d=(r-l)/3,a=l+d,b=r-d;
        if(f(a)<=f(b)) r=b;
        else l=a;
    }
    return (l+r)/2;
}
