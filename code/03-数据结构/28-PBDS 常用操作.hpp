// PBDS 常用操作
// 优先级 S*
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
