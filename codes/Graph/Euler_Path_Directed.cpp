#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
using ll = long long;

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    vector<int> indeg(n + 1);
    vector<int> outdeg(n + 1);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        adj[a].push_back(b);
        indeg[b]++;
        outdeg[a]++;
    }

    vector<int> path;
    auto dfs = [&](int src) -> void {
        vector<int> st= {src};

        while (!st.empty()) {
            int cur = st.back();

            if (adj[cur].size()) {
                int nbr = adj[cur].back();
                adj[cur].pop_back();
                st.push_back(nbr);
            } else {
                path.push_back(cur);
                st.pop_back();
            }
        }
    };

    for (int i = 1; i <= n; i++) {
        int target;
        if (i == 1) {
            target = 1;
        } else if (i == n) {
            target = -1;
        } else {
            target = 0;
        }
        if (outdeg[i] - indeg[i] != target) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
    }

    dfs(1);
    if ((int)path.size() != m + 1) {
        cout << "IMPOSSIBLE\n";
    } else {
        reverse(path.begin(), path.end());
        for (auto v : path) {
            cout << v << ' ';
        }
        cout << '\n';
    }

    return 0;
}
