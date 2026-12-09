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

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    int timer = 0;
    vector<int> dfn(n + 1);
    vector<int> low(n + 1);
    vector<int> idx(n + 1);
    vector<bool> is_ap(n + 1);

    auto dfs = [&](int src) -> void {
        int root_child = 0;
        vector<pair<int, int>> st;
        auto enter = [&](int v, int p) -> void {
            dfn[v] = low[v] = ++timer;
            st.emplace_back(v, p);
        };

        enter(src, -1);
        while (!st.empty()) {
            auto [cur, parent] = st.back();

            if (idx[cur] < (int)adj[cur].size()) {
                int nbr = adj[cur][idx[cur]++];
                if (!dfn[nbr]) {
                    enter(nbr, cur);
                } else if (nbr != parent) {
                    low[cur] = min(low[cur], dfn[nbr]);
                }
            } else {
                st.pop_back();
                if (parent != -1) {
                    low[parent] = min(low[parent], low[cur]);
                    if (low[cur] >= dfn[parent]) {
                        if (parent == src) {
                            root_child++;
                        } else {
                            is_ap[parent] = true;
                        }
                    }
                }
            }
        }
        if (root_child > 1) {
            is_ap[src] = true;
        }
    };

    for (int i = 1; i <= n; i++) {
        if (!dfn[i]) {
            dfs(i);
        }
    }

    vector<int> ap;
    for (int i = 1; i <= n; i++) {
        if (is_ap[i]) {
            ap.push_back(i);
        }
    }

    cout << ap.size() << '\n';
    for (auto v : ap) {
        cout << v << ' ';
    }
    if (ap.size()) {
        cout << '\n';
    }

    return 0;
}
