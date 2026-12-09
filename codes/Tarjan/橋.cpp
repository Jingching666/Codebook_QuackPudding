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

    vector<vector<int>> g(n + 1);
    vector<int> edge;

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back((int)edge.size());
        edge.push_back(b);
        g[b].push_back((int)edge.size());
        edge.push_back(a);
    }

    int timer = 0;
    vector<int> dfn(n + 1);
    vector<int> low(n + 1);
    vector<int> idx(n + 1);
    vector<pair<int, int>> bridges;

    auto dfs = [&](int src) -> void {
        vector<pair<int, int>> st;
        auto enter = [&](int v, int par_edge) -> void {
            dfn[v] = low[v] = ++timer;
            st.emplace_back(v, par_edge);
        };

        enter(src, -1);
        while (!st.empty()) {
            auto [cur, parent_edge] = st.back();

            if (idx[cur] < (int)g[cur].size()) {
                int eid = g[cur][idx[cur]++];
                int nbr = edge[eid];
                if (!dfn[nbr]) {
                    enter(nbr, eid);
                } else {
                    if (eid != (parent_edge ^ 1)) {
                        low[cur] = min(low[cur], dfn[nbr]);
                    }
                }
            } else {
                st.pop_back();
                if (parent_edge != -1) {
                    int parent = edge[parent_edge ^ 1];
                    low[parent] = min(low[parent], low[cur]);
                    if (low[cur] > dfn[parent]) {
                        bridges.emplace_back(parent, cur);
                    }
                }
            }
        }

    };

    for (int i = 1; i <= n; i++) {
        if (!dfn[i]) {
            dfs(i);
        }
    }

    cout << bridges.size() << '\n';
    for (auto [u, v] : bridges) {
        cout << u << ' ' << v << '\n';
    }

    return 0;
}
