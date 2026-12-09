#include<iostream>
#include<vector>

using namespace std;

long long lowbit(int x){
    return x & -x;
}

// BIT：單點加值、前綴和查詢
// 1-indexed，modify/query 皆為 O(log n)
struct BIT{
    vector<long long> bit;
    int n;

    void init(int _n){
        n = _n;
        bit.resize(n+1,0);
    }

    // 查詢 [1,x] 的總和
    long long query(int x) const {
        long long sum = 0;
        for(; x; x -= lowbit(x)) sum += bit[x];
        return sum;
    }

    // 將第 x 個元素加上 val
    void modify(int x, long long val){
        for(; x <= n; x += lowbit(x)){
            bit[x] += val;
        }
    }

    // 找最小的 x，使 query(x) >= k
    // 若 BIT 維護出現次數，即為第 k 小元素
    // 原始陣列的所有元素必須非負
    // Time: O(log n)
    // 若 k > query(n)，回傳 n+1
    // k 必須 >= 1
    int kth(long long k) const {
        int x = 0;
        int step = 1;

        // 找不超過 n 的最大 2 的冪次
        while(step <= n/2) step <<= 1;

        // 從最高位開始嘗試往右跳
        for(; step; step >>= 1){
            int nx = x + step;

            if(nx <= n && bit[nx] < k){
                k -= bit[nx];
                x = nx;
            }
        }

        return x+1;
    }
};

long long N,Q;
long long type,a,b,u,k;

// 雙 BIT：區間加值、區間總和查詢
// 定義差分陣列 d[i] = A[i] - A[i-1]
// D  維護 d[i]
// xD 維護 i * d[i]
//
// 原始陣列單點值：
// A[x] = D.query(x)
//
// 原始陣列前綴和：
// prefix(x) = (x+1)*D.query(x) - xD.query(x)
//
// 原始陣列區間和：
// sum(l,r) = prefix(r) - prefix(l-1)

int main(){
    cin >> N >> Q;

    BIT D,xD;
    D.init(N);
    xD.init(N);

    // 初始化差分陣列
    // 相當於對每個區間 [i,i] 加上 a
    for(int i=1;i<=N;i++){
        cin >> a;

        // d[i] += a
        D.modify(i,a);
        xD.modify(i, i*a);

        // d[i+1] -= a
        // 讓 a 的影響只存在於位置 i
        if(i+1 <= N){
            D.modify(i+1,-a);
            xD.modify(i+1, -a*(i+1));
        }
    }

    while(Q--){
        cin >> type;

        if(type == 1){
            cin >> a >> b >> u;

            // 區間 [a,b] 的所有元素加上 u
            // 差分陣列只需要修改兩個位置
            // d[a] += u
            // d[b+1] -= u

            D.modify(a,u);
            xD.modify(a, a*u);

            if(b + 1 <= N){
                D.modify(b+1,-u);
                xD.modify(b+1, -u*(b+1));
            }
        }
        else{
            cin >> k;

            // 查詢原始陣列 A[k]
            // A[k] = prefix(k) - prefix(k-1)
            cout << (k+1) * D.query(k) - xD.query(k)
                 - k * D.query(k-1) + xD.query(k-1)
                 << endl;
        }
    }
}