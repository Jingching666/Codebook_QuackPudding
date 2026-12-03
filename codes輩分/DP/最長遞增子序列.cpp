vector<int> S;
int solve() {
    vector<int> DP(S.size());
    int ans = 0;
    for (int i = 0; i < S.size(); ++i) {
        DP[i] = 0;
        for (int j = 0; j < i; ++j) {
            if (S[i] > S[j])
            DP[i] = max(DP[i], DP[j]);
        }
        DP[i] += 1;
        ans = max(ans, DP[i]);
    }
    return ans;
}
// 優化
vector<int> S;
int solve() {
    if (S.size() == 0) return 0;
    vector<int> V; // 滿足 DP[x] = i 的最小值
    V.emplace_back(S[0]);
    for (size_t i = 1; i < S.size(); ++i) {
        if (S[i] > V.back())
            V.emplace_back(s[i]);
        else
            *lower_bound(V.begin(), V.end(), S[i]) = S[i];
    }
    return V.size(); // V 陣列的長度等同於答案
}
