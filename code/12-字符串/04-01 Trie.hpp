// 01 Trie
// 优先级 S
// 无符号 64 位多重集合，0 为永久空节点。M 预留根和每次插入最多 64 个孩子。
class BinTrie {
    using U=unsigned long long;
    struct Node {
        int sum;
        array<int,2> son;
    };
    Node tr[M];
    int tot,root;

    void insert(int &p,U x,int k) {
        if(!p) p=++tot,tr[p]={};
        ++tr[p].sum;
        if(k>=0) insert(tr[p].son[x>>k&1],x,k-1);
    }

    public:
    void init() { tot=root=0,tr[0]={}; }

    void insert(U x) { insert(root,x,63); }

    bool erase(U x) {
        int st[65],p=root;
        st[0]=p;
        for(int k=63;k>=0;k--) {
            p=tr[p].son[x>>k&1];
            if(!tr[p].sum) return false;
            st[64-k]=p;
        }
        for(int p:st) --tr[p].sum;
        return true;
    }

    optional<U> query(U x) { // 最大异或值
        if(!tr[root].sum) return nullopt;
        U res=0;
        int p=root;
        for(int k=63;k>=0;k--) {
            int t=x>>k&1,to=tr[p].son[t^1];
            if(tr[to].sum) res|=1ULL<<k,p=to;
            else p=tr[p].son[t];
        }
        return res;
    }
} bt;
