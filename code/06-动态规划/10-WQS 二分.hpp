// WQS 二分
// 优先级 A*
// 恰选 k 项的最小代价。原代价关于选取数须离散凸。
// f(x) 返回 {原代价+x*选取数,选取数} 的最优值，同价取较大数量。
template<class F>
int solve(int k,int l,int r,F f) {
    while(l<r) {
        int mid=(__int128)r-((__int128)r-l)/2;
        if(f(mid).second>=k) l=mid;
        else r=mid-1;
    }
    return (__int128)f(l).first-(__int128)l*k;
}
// 事先选足够宽的整数惩罚范围，保证目标 k 有支撑斜率。
