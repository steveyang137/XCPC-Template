// 二维点
// 优先级 S
// 适用 二维点和向量的公共表示，供其他二维板子共用。
// 用法 P{x,y} 建点，b-a 得方向。sort 使用字典序，浮点几何零值用 sgn。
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
