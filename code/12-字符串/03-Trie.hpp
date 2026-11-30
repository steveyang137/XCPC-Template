// Trie
// 优先级 A
// 小写字母，根为 0，M 为节点容量。重复串按次数统计。
class Trie {
    int trie[M][26],sum[M],ed[M],tot;

    int find(const string &s) {
        int p=0;
        for(char c:s) if(!(p=trie[p][c-'a'])) return -1;
        return p;
    }

    public:
    void init() {
        tot=sum[0]=ed[0]=0;
        fill(trie[0],trie[0]+26,0);
    }

    void insert(const string &s) {
        int p=0;
        ++sum[p];
        for(char c:s) {
            int &to=trie[p][c-'a'];
            if(!to) {
                to=++tot,sum[to]=ed[to]=0;
                fill(trie[to],trie[to]+26,0);
            }
            p=to,++sum[p];
        }
        ++ed[p];
    }

    int query(const string &s) {
        int p=find(s);
        return p<0?0:ed[p];
    }

    int prefix(const string &s) {
        int p=find(s);
        return p<0?0:sum[p];
    }
} trie;
