#include <iostream>
#include <vector>

using namespace std;
using ll = long long;

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        a--; b--;

        adj[a].push_back(b);
    }

    constexpr int MOD = 1e9 + 7;
    vector<vector<ll>> dp((1 << n), vector<ll>(n));
    dp[1][0] = 1;

    for (int mask = 1; mask < (1 << n); mask += 2) {
        if ((mask >> (n - 1)) & 1) continue;
        for (int v = 0; v < n; v++) {
            if ((mask >> v) & 1) {
                for (auto nbr : adj[v]) {
                    if ((mask >> nbr) & 1) {
                        continue;
                    } else {
                        dp[mask | (1 << nbr)][nbr] = (dp[mask | (1 << nbr)][nbr] + dp[mask][v]) % MOD;
                    }
                }
            }
        }
    }

    cout << dp[(1 << n) - 1][n - 1] << '\n';

    return 0;
}
