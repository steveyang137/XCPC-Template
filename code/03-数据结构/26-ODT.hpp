// ODT
// 优先级 S*
// 适用 区间赋值频繁且同值段通常较少的数据，构造数据下可能退化。
// 用法 init(n,a)，modify(l,r,d) 赋值，add(l,r,d) 加值，query(l,r) 求闭区间和。
// 随机数据常用；最坏单次 O(n log n)。区间加、赋值、求和。
class ODT {
    struct Node {
        int l,r;
        mutable int v;
        bool operator<(const Node &o)const { return l<o.l; }
    };
    set<Node> s;
    int n;

    auto split(int x) {
        if(x==n+1) return s.end();
        auto it=prev(s.upper_bound({x,0,0}));
        auto [l,r,v]=*it;
        if(l==x) return it;
        s.erase(it),s.insert({l,x-1,v});
        return s.insert({x,r,v}).first;
    }

public:
    void init(int m,const int a[]) {
        n=m,s.clear();
        for(int i=1;i<=n;i++) s.insert({i,i,a[i]});
    }

    void modify(int l,int r,int d) {
        auto y=split(r+1),x=split(l);
        s.erase(x,y),s.insert({l,r,d});
    }

    void add(int l,int r,int d) {
        auto y=split(r+1),x=split(l);
        for(;x!=y;x++) x->v+=d;
    }

    int query(int l,int r) {
        auto y=split(r+1),x=split(l);
        int ans=0;
        for(;x!=y;x++) ans+=(x->r-x->l+1)*x->v;
        return ans;
    }
};
