#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

vector<long long> a, b; // b 是離散化後的值域
struct PSEG{
    struct Node{
        int cnt, lc, rc; // cnt = 這個值域區間內有幾個數
    };
    vector<Node> seg;
    vector<int> root; // root[i] = 插入 a[1..i] 之後的版本
    int n; // 值域大小
    void init(int _n, int N){
        n = _n;
        seg.reserve(N*20 + 10);
        seg.push_back({0,0,0}); // 0 號節點當空節點
        root.push_back(0);      // 版本 0 = 空樹
    }
    // 在 prev 的基礎上,把值域位置 p 的計數 +1,回傳新節點
    int modify(int prev, int p, int l, int r){
        Node tmp = seg[prev];
        tmp.cnt++;
        seg.push_back(tmp);
        int id = seg.size() - 1;
        if(l == r) return id;
        int m = (l+r)/2;
        if(p <= m){
            int L = modify(seg[prev].lc, p, l, m);
            seg[id].lc = L;
        }
        else{
            int R = modify(seg[prev].rc, p, m+1, r);
            seg[id].rc = R;
        }
        return id;
    }
    // u = root[l-1], v = root[r],在值域上找第 k 小
    int query(int u, int v, int k, int l, int r){
        if(l == r) return l;
        int m = (l + r) / 2;
        int c = seg[seg[v].lc].cnt - seg[seg[u].lc].cnt; // 左半邊有幾個數
        if(k <= c) return query(seg[u].lc, seg[v].lc, k, l, m);
        return query(seg[u].rc, seg[v].rc, k - c, m+1, r);
    }
};
// 找區間第k小
int N,Q;
int l,r,k;
int main(){
    PSEG s;
    cin >> N >> Q;
    a.resize(N+1);
    for(int i=1;i<=N;i++) cin >> a[i];
    b.assign(a.begin()+1, a.end());
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    int M = b.size();
    s.init(M, N);
    for(int i=1;i<=N;i++){
        int p = lower_bound(b.begin(), b.end(), a[i]) - b.begin() + 1;
        s.root.push_back(s.modify(s.root[i-1], p, 1, M));
    }
    while(Q--){
        cin >> l >> r >> k; // 區間 [l, r] 的第 k 小
        cout << b[s.query(s.root[l-1], s.root[r], k, 1, M) - 1] << "\n";
    }
}