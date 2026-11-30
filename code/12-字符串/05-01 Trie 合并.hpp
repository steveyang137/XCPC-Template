// 01 Trie 合并
// 优先级 A
// 无符号 64 位。两棵 Trie 不共享节点，merge 后只保留返回根。
class BinTrie {
    using U=unsigned long long;
    struct Node {
        int sum;
        array<int,2> son;
    };
    Node tr[M];
    int tot;

    public:
    void init() { tot=0,tr[0]={}; }

    void insert(int &p,U x,int k=63) {
        if(!p) p=++tot,tr[p]={};
        ++tr[p].sum;
        if(k>=0) insert(tr[p].son[x>>k&1],x,k-1);
    }

    int merge(int p,int q,int k=63) {
        if(!p||!q) return p?p:q;
        tr[p].sum+=tr[q].sum;
        if(k>=0) for(int i=0;i<2;i++) tr[p].son[i]=merge(tr[p].son[i],tr[q].son[i],k-1);
        return p;
    }

    optional<U> query(int p,U x) {
        if(!p) return nullopt;
        U res=0;
        for(int k=63;k>=0;k--) {
            int t=x>>k&1,to=tr[p].son[t^1];
            if(to) res|=1ULL<<k,p=to;
            else p=tr[p].son[t];
        }
        return res;
    }
} bt;
