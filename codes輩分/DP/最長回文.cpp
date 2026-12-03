int solve(string S) {
    int n = S.size();
    vector<vector<int>> DP(n, vector<int>(n));
    for (int i = 0; i < n; ++i) DP[i][i] = 1;
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            if (S[l] == S[r]) DP[l][r] = DP[l + 1][r - 1] + 2;
            else DP[l][r] = max(DP[l + 1][r], DP[l][r - 1]);
        }
    }
    return DP[0][n - 1];
}
