// 0,1 背包 , 拿或不拿
int DP[MAXW] = {};
int solve() {
    for (int x = 1; x <= n; ++x)
        for (int y = W; y >= w[x]; --y)
            DP[y] = max(DP[y], DP[y - w[x]] + c[x]);
    return DP[W];
}
// 完全背包, 拿無限次
DP[x][y] = 0 (x=0)
DP[x][y] = max(DP[x-1][y], DP[x][y-w[x]] + c[x]);

// Hard ???
const int MAXN = 201;
int c[MAXN], n; // input
int dp[MAXN][MAXN][MAXN];
int dfs(int l, int r, int k) {
    if (l > r) return 0;
    if (dp[l][r][k]) return dp[l][r][k];
    int ans = dfs(l, r - 1, 0) + (1 + k) * (1 + k);
    for (int i = r - 1; i >= l; --i)
        if (c[i] == c[r])
            ans = max(ans, dfs(l, i, k + 1) + dfs(i + 1, r - 1, 0));
    return dp[l][r][k] = ans;
}
