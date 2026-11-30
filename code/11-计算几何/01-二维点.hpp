// 二维点
// 优先级 S
// 其余二维板子共用 P。排序用精确比较，几何判定用 sgn。
constexpr long double eps=1e-12L;

int sgn(long double x) {
    return x>eps?1:x<-eps?-1:0;
}

struct P {
    long double x,y;

    P operator+(P b)const { return {x+b.x,y+b.y}; }
    P operator-(P b)const { return {x-b.x,y-b.y}; }
    P operator*(long double k)const { return {x*k,y*k}; }
    P operator/(long double k)const { return {x/k,y/k}; }
    bool operator<(P b)const { return x!=b.x?x<b.x:y<b.y; }
    bool operator==(P b)const { return x==b.x&&y==b.y; }
};
