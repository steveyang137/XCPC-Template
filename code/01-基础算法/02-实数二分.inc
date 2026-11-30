// 实数二分
// 优先级 A
// check 先假后真，区间应夹住分界点。
for(int i=0;i<100;i++) {
    long double mid=l+(r-l)/2;
    if(check(mid)) r=mid;
    else l=mid;
}
// l、r 分别逼近边界；迭代次数按精度要求调整。
