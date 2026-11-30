// PBDS 常用操作
// 优先级 S*
// 适用 GCC 环境下需要动态排名和第 k 小，且允许重复值。
// 用法 公共区引入两个 PBDS 头，tr.clear() 清空；add 和 erase 用同一对 {x,id}，kth 从 1 开始。
// GCC PBDS 头文件放公共区：ext/pb_ds/assoc_container.hpp、ext/pb_ds/tree_policy.hpp。
// 第二关键字用唯一 id，LLONG_MIN 保留给查询。
using namespace __gnu_pbds;
using Key=pair<int,int>;
using Tree=tree<Key,null_type,less<Key>,rb_tree_tag,tree_order_statistics_node_update>;

Tree tr;

void add(int x,int id) { tr.insert({x,id}); }

void erase(int x,int id) { tr.erase({x,id}); }

int rank(int x) { return tr.order_of_key({x,LLONG_MIN})+1; }

int kth(int k) { return tr.find_by_order(k-1)->first; } // 保证 k 合法
