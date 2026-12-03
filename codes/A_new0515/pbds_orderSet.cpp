#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace __gnu_pbds;

// 不可重複
typedef tree<
    int,
    null_type,
    less<int>,
    rb_tree_tag,
    tree_order_statistics_node_update
> ordered_set;

// 可重複，insert 時使用 {value, uid++}
typedef tree<
    pair<int, int>,
    null_type,
    less<pair<int, int>>,
    rb_tree_tag,
    tree_order_statistics_node_update
> ordered_multiset;

ordered_set st;

st.insert(x);
st.erase(x);
st.find(x);

st.find_by_order(k);
    第 k 小，0-indexed
    回傳 iterator

st.order_of_key(x);
    嚴格小於 x 的元素數量


ordered_multiset mst;
int uid = 0;

mst.insert({x, uid++});

第 k 小：
mst.find_by_order(k)->first;

小於 x：
mst.order_of_key({x, INT_MIN});

小於等於 x：
mst.order_of_key({x, INT_MAX});

x 出現次數：
mst.order_of_key({x, INT_MAX})
- mst.order_of_key({x, INT_MIN});

刪除一個 x：
auto it = mst.lower_bound({x, INT_MIN});
if (it != mst.end() && it->first == x)
    mst.erase(it);
