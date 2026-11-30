// AC 自动机
// 优先级 S
// 小写字母，模式串非空。先全部 insert，再 build，查询可重复。
class AC {
    int trie[M][26],fail[M],ord[M],tot;

    public:
    long long cnt[M];

    void init() {
        tot=fail[0]=0;
        fill(trie[0],trie[0]+26,0);
    }

    int insert(const string &s) {
        int p=0;
        for(char c:s) {
            int &to=trie[p][c-'a'];
            if(!to) {
                to=++tot,fail[to]=0;
                fill(trie[to],trie[to]+26,0);
            }
            p=to;
        }
        return p;
    }

    void build() {
        queue<int> q;
        for(int to:trie[0]) if(to) q.push(to);
        int k=0;
        while(!q.empty()) {
            int p=q.front();
            q.pop(),ord[++k]=p;
            for(int i=0;i<26;i++) {
                int &to=trie[p][i],t=trie[fail[p]][i];
                if(to) fail[to]=t,q.push(to);
                else to=t;
            }
        }
    }

    void query(const string &s) {
        fill(cnt,cnt+tot+1,0);
        int p=0;
        for(char c:s) p=trie[p][c-'a'],++cnt[p];
        for(int i=tot;i;i--) {
            int p=ord[i];
            cnt[fail[p]]+=cnt[p];
        }
    }
} ac;
// 模式串出现次数为 ac.cnt[insert 时返回的节点]，含重叠匹配。
