// DAG Reachability (Bitset DP)
// adj: 原本的有向圖，1-indexed
// ans[u][v]: u 是否可以到達 v（包含自己）
// Time: O(n + m + m * MAXN / 64)
// Space: O(n * MAXN / 64 + n + m) words

const int MAXN = 50003;
vector<bitset<MAXN>> ans;

void reachability(int n, const vector<vector<int>> &adj){
    vector<int> out(n+1);
    vector<vector<int>> radj(n+1);
    ans.assign(n+1, 0);

    // 建立反向圖，計算出度
    for(int u=1;u<=n;u++){
        for(int v : adj[u]){
            radj[v].push_back(u);
            out[u]++;
        }
    }

    queue<int> q;
    for(int i=1;i<=n;i++){
        ans[i].set(i);
        if(out[i] == 0) q.push(i);
    }

    // 反向拓樸排序
    while(!q.empty()){
        int now = q.front();
        q.pop();

        for(int v : radj[now]){
            ans[v] |= ans[now];

            if(--out[v] == 0)
                q.push(v);
        }
    }
    // ans[u].count() 能到幾個
}