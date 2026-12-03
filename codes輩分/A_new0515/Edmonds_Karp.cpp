int n;
int cap[MXN][MXN];
vector<int> adj[MXN];

int bfs(int s, int t, vector<int>& parent) {
    fill(parent.begin(), parent.end(), -1);
    parent[s] = -2;
    queue<pair<int, int>> q; // 儲存 {節點, cf(P)}
    q.push({s, INF});

    while (!q.empty()) {
        int cur = q.front().first;
        int flow = q.front().second;
        q.pop();

        for (int next : adj[cur]) {

            // 判斷此點是否走過
            if (parent[next] == -1 && cap[cur][next]) {
                parent[next] = cur;

                // new_flow 就是傳路徑上最小的 flow，也就是 cf(P)
                int new_flow = min(flow, cap[cur][next]);
                if (next == t)  // 如果走到 t 就是找到 path 了
                    return new_flow;

                q.push({next, new_flow});
            }
        }
    }
    return 0;
}

int Edmonds_Karp(int s, int t) {
    int flow = 0;
    vector<int> aug_path(n);
    int new_flow;

    while (new_flow = bfs(s, t, aug_path)) {  // 找一條 augmenting path P
        flow += new_flow;
        int cur = t;
        while (cur != s) {  // 沿著 augmenting path P 走
            int prev = aug_path[cur];

            // e = (cur, prev), eR = (prev, cur)
            cap[prev][cur] -= new_flow;
            cap[cur][prev] += new_flow;

            cur = prev;
        }
    }
    return flow;
}
// 程式碼修改自 CP-algorithms
