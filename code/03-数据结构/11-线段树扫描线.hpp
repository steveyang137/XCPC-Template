// 线段树扫描线
// 优先级 A
// 矩形并面积，传入 {x1,y1,x2,y2}。N 大于不同 y 坐标数；坐标差与面积须能放入 long long。
class SegTree {
    struct Edge { long long x,y1,y2; int op; };
    struct Node {
        int cnt;
        long long len;
    } tr[N<<2];

#define mid (((pr-pl)>>1)+pl)
#define ls (p<<1)
#define rs (p<<1|1)

    vector<long long> ys;

    void pushup(int p,int pl,int pr) {
        tr[p].len=tr[p].cnt?ys[pr+1]-ys[pl]:pl==pr?0:tr[ls].len+tr[rs].len;
    }

    void modify(int p,int pl,int pr,int l,int r,int op) {
        if(l<=pl&&pr<=r) tr[p].cnt+=op;
        else {
            if(l<=mid) modify(ls,pl,mid,l,r,op);
            if(mid+1<=r) modify(rs,mid+1,pr,l,r,op);
        }
        pushup(p,pl,pr);
    }

    public:
    long long solve(const vector<array<long long,4> > &a) {
        vector<Edge> e;
        ys.clear();
        for(auto [x1,y1,x2,y2]:a) {
            if(x1>=x2||y1>=y2) continue;
            e.push_back({x1,y1,y2,1}),e.push_back({x2,y1,y2,-1});
            ys.push_back(y1),ys.push_back(y2);
        }
        if(e.empty()) return 0;
        sort(e.begin(),e.end(),[](Edge a,Edge b) { return a.x<b.x; });
        sort(ys.begin(),ys.end());
        ys.erase(unique(ys.begin(),ys.end()),ys.end());
        int m=ys.size()-1;
        fill(tr,tr+(m<<2),Node{});
        long long ans=0,pre=e[0].x;
        for(auto [x,y1,y2,op]:e) {
            ans+=tr[1].len*(x-pre),pre=x;
            int l=lower_bound(ys.begin(),ys.end(),y1)-ys.begin();
            int r=lower_bound(ys.begin(),ys.end(),y2)-ys.begin()-1;
            modify(1,0,m-1,l,r,op);
        }
        return ans;
    }
} sgt;
#undef mid
#undef ls
#undef rs
