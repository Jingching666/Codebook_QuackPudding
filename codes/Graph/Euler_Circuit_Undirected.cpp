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
    vector<vector<pair<int, int>>> adj(n + 1);
    vector<int> deg(n + 1);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].emplace_back(b, i);
        adj[b].emplace_back(a, i);
        deg[a]++;
        deg[b]++;
    }

    for (int i = 1; i <= n; i++) {
        if (deg[i] & 1) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
    }

    vector<bool> used(m);
    vector<int> path;
    vector<int> idx(n + 1);

    auto dfs = [&](int src) -> void {
        vector<int> st = {src};

        while (!st.empty()) {
            int cur = st.back();

            if (idx[cur] < (int)adj[cur].size()) {
                auto [nbr, eid] = adj[cur][idx[cur]++];
                if (!used[eid]) {
                    st.push_back(nbr);
                    used[eid] = true;
                }
            } else {
                path.push_back(cur);
                st.pop_back();
            }
        }
    };

    dfs(1);
    reverse(path.begin(), path.end());
    if ((int)path.size() == m + 1) {
        for (auto v : path) {
            cout << v << ' ';
        }
        cout << '\n';
    } else {
        cout << "IMPOSSIBLE\n";
    }

    return 0;
}
