// Binary Trie (01 Trie)
// 插入非負整數、查詢最大 XOR 值
// N: 最高 bit 的 index (0-indexed)
// insert/query: O(N)
// Space: O(n*N)

const int N = 30; // 支援 [0, 2^31-1]

struct Trie{
    struct Data{
        int nxt[2]={0,0}; // 0、1 的子節點，0 表示不存在
    };

    int sz=0; // 目前最後一個節點的編號
    vector<Data> arr;

    // n: 預計最多插入的數字個數
    // 節點 0 為 root，每個數字最多新增 N+1 個節點
    void init(int n){
        sz=0;
        arr.assign(1+n*(N+1),Data{});
    }

    // 插入數字 n，從最高 bit 開始
    void insert(int n){
        int now=0;
        for(int i=N;i>=0;i--){
            int v=(n>>i)&1; // 取得第 i 個 bit

            // 若對應的子節點不存在，就建立新節點
            if(!arr[now].nxt[v]){
                arr[now].nxt[v]=++sz;
            }
            now=arr[now].nxt[v];
        }
    }

    // 回傳 max(n XOR x)，x 為 Trie 中的任意數字
    // 注意：回傳的是 XOR 結果，不是 x 本身
    // 若 Trie 為空，回傳 -1
    int query(int n){
        if(sz==0) return -1;

        int now=0, ret=0;
        for(int i=N;i>=0;i--){
            int v=(n>>i)&1;

            // 優先選擇相反的 bit，使 XOR 結果為 1
            if(arr[now].nxt[1-v]){
                ret+=(1<<i);
                now=arr[now].nxt[1-v];
            }
            // 若不存在相反的 bit，只能選擇相同的 bit
            else{
                now=arr[now].nxt[v];
            }
        }
        return ret;
    }
};