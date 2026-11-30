// 树哈希
// 优先级 S*
// 适用 比较儿子无序的有根树形状，可接受极小的哈希碰撞概率。
// 用法 同批保持 seed 一致，建好 g 后比较 dfs(root,0)。无根树取每个重心为根再比较。
// 有根树同构哈希。同批比较使用同一个随机种子。
vector<int> g[N];
uint64_t seed=chrono::steady_clock::now().time_since_epoch().count();

uint64_t mix(uint64_t x) {
    x+=seed+0x9e3779b97f4a7c15ULL;
    x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
    x=(x^(x>>27))*0x94d049bb133111ebULL;
    return x^(x>>31);
}

uint64_t dfs(int p,int fat) {
    uint64_t h=1;
    for(int to:g[p]) if(to!=fat) h+=mix(dfs(to,p));
    return h;
}
// 无根树可分别以每个重心为根，比较排序后的哈希；仍有碰撞概率。
