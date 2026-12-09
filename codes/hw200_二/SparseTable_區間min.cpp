// Sparse Table (RMQ) 區間最小值查詢
// Build: O(n log n), Query: O(1)
// Space: O(n log n)
// 0-indexed, query(l,r) 包含左右端點
// 不支援修改，適用於 min/max/gcd

const int MAXN = 200005;
const int MAXN_LOG = 18;

int n;
int Arr[MAXN];
int Sparse[MAXN_LOG][MAXN];

void init(){
    for(int i=0;i<n;i++)
        Sparse[0][i] = Arr[i];

    for(int k=1;(1<<k)<=n;k++){
        for(int i=0;i+(1<<k)<=n;i++){
            Sparse[k][i] = min(
                Sparse[k-1][i],
                Sparse[k-1][i+(1<<(k-1))]
            );
        }
    }
}

int query(int l, int r){
    int k = std::__lg(r-l+1); // floor(log2(r-l+1))
    return min(Sparse[k][l], Sparse[k][r-(1<<k)+1]);
}

// 使用方式：
for(int i=0;i<n;i++) cin >> Arr[i];
init();
cout << query(2,5); // Arr[2~5] 的最小值