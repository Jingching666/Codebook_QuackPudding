#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

vector<long long> a; // 1-indexed 原始陣列

//區間和
// ===== 版本 1:單點修改 + 區間查詢 =====
struct SEG1{
    vector<long long> seg;
    int n;
    void init(int _n){
        n = _n;
        seg.resize(4*n+4);
        build(1,n);
    }
    void pull(int id){
        seg[id] = seg[id*2] + seg[id*2 + 1];    // 想改 min:min(...)
    }
    void build(int l,int r,int id = 1){
        if(l == r){
            seg[id] = a[l];
            return;
        }
        int m = (l+r)/2;
        build(l,m,id*2);
        build(m+1,r,id*2 + 1);
        pull(id);
    }
    void modify(int p,int l,int r,int id = 1){  // 先改 a[p],再呼叫
        if(p < l || p > r) return;
        if(l == r){
            seg[id] = a[l];
            return;
        }
        int m = (l+r)/2;
        modify(p,l,m,id*2);
        modify(p,m+1,r,id*2 + 1);
        pull(id);
    }
    long long query(int ql,int qr,int l,int r,int id = 1){
        if(qr < l || r < ql) return 0;      // 不相交,回傳單位元 (min 用 INF)
        if(ql <= l && r <= qr) return seg[id];
        int m = (l+r)/2;
        return query(ql,qr,l,m,id*2) + query(ql,qr,m+1,r,id*2 + 1);
    }
    // 線段樹上二分:前綴和 >= k 的最小位置 (元素要 >= 0,且總和 >= k)
    int find_prefix(long long k,int l,int r,int id = 1){
        if(l == r) return l;
        int m = (l+r)/2;
        if(seg[id*2] >= k) return find_prefix(k,l,m,id*2);
        return find_prefix(k - seg[id*2],m+1,r,id*2 + 1); // 左邊整段吃掉,k 扣掉再往右
    }
};

// ===== 版本 2:區間加 + 單點查詢 (不用 push,tag 留在節點上) =====
struct SEG2{
    vector<long long> tag;
    int n;
    void init(int _n){
        n = _n;
        tag.assign(4*n+4, 0);
    }
    void modify(int ql,int qr,long long v,int l,int r,int id = 1){
        if(qr < l || r < ql) return;
        if(ql <= l && r <= qr){
            tag[id] += v;
            return;
        }
        int m = (l+r)/2;
        modify(ql,qr,v,l,m,id*2);
        modify(ql,qr,v,m+1,r,id*2 + 1);
    }
    long long query(int p,int l,int r,int id = 1){  // 回傳加了多少 (答案 = a[p] + 它)
        if(l == r) return tag[id];
        int m = (l+r)/2;
        if(p <= m) return tag[id] + query(p,l,m,id*2);
        return tag[id] + query(p,m+1,r,id*2 + 1);
    }
};

// ===== 版本 3:懶惰標記,區間加 + 區間查詢 =====
struct SEG3{
    vector<long long> seg, tag; // tag[id] = 還沒傳給小孩的加值
    int n;
    void init(int _n){
        n = _n;
        seg.resize(4*n+4);
        tag.assign(4*n+4, 0);
        build(1,n);
    }
    void pull(int id){
        seg[id] = seg[id*2] + seg[id*2 + 1];
    }
    void build(int l,int r,int id = 1){
        if(l == r){
            seg[id] = a[l];
            return;
        }
        int m = (l+r)/2;
        build(l,m,id*2);
        build(m+1,r,id*2 + 1);
        pull(id);
    }
    void give(int l,int r,int id,long long v){  // 整段 [l,r] 加 v
        seg[id] += v * (r - l + 1);     // 想改 min:seg[id] += v
        tag[id] += v;
    }
    void push(int l,int r,int id){
        if(tag[id] == 0) return;
        int m = (l+r)/2;
        give(l,m,id*2,tag[id]);
        give(m+1,r,id*2 + 1,tag[id]);
        tag[id] = 0;
    }
    void modify(int ql,int qr,long long v,int l,int r,int id = 1){
        if(qr < l || r < ql) return;
        if(ql <= l && r <= qr){
            give(l,r,id,v);
            return;
        }
        push(l,r,id);                   // push before cut
        int m = (l+r)/2;
        modify(ql,qr,v,l,m,id*2);
        modify(ql,qr,v,m+1,r,id*2 + 1);
        pull(id);
    }
    long long query(int ql,int qr,int l,int r,int id = 1){
        if(qr < l || r < ql) return 0;
        if(ql <= l && r <= qr) return seg[id];
        push(l,r,id);
        int m = (l+r)/2;
        return query(ql,qr,l,m,id*2) + query(ql,qr,m+1,r,id*2 + 1);
    }
};

// ===== 版本 4:區間最大值 + 線段樹上二分 (單點修改) =====
// 若搭配懶惰標記,往下走之前要先 push(l,r,id)
struct SEG4{
    vector<long long> seg;
    int n;
    void init(int _n){
        n = _n;
        seg.resize(4*n+4);
        build(1,n);
    }
    void pull(int id){
        seg[id] = max(seg[id*2], seg[id*2 + 1]);
    }
    void build(int l,int r,int id = 1){
        if(l == r){
            seg[id] = a[l];
            return;
        }
        int m = (l+r)/2;
        build(l,m,id*2);
        build(m+1,r,id*2 + 1);
        pull(id);
    }
    void modify(int p,int l,int r,int id = 1){
        if(p < l || p > r) return;
        if(l == r){
            seg[id] = a[l];
            return;
        }
        int m = (l+r)/2;
        modify(p,l,m,id*2);
        modify(p,m+1,r,id*2 + 1);
        pull(id);
    }
    // 從 ql 開始,第一個 a[p] >= x 的 p,找不到回傳 -1
    int find_first(int ql,long long x,int l,int r,int id = 1){
        if(r < ql || seg[id] < x) return -1;    // 不相交 or 這段最大值不夠大
        if(l == r) return l;
        int m = (l+r)/2;
        int res = find_first(ql,x,l,m,id*2);
        if(res != -1) return res;               // 左邊有就不用看右邊
        return find_first(ql,x,m+1,r,id*2 + 1);
    }
};

int N,Q;
int type,l,r;
long long x;
SEG3 s;
int main(){
    cin >> N >> Q;
    a.resize(N+1);
    for(int i=1;i<=N;i++) cin >> a[i];
    s.init(N);
    while(Q--){
        cin >> type >> l >> r;
        if(type == 1){
            cin >> x;
            s.modify(l,r,x,1,N);
        }
        else cout << s.query(l,r,1,N) << "\n";
    }
}
