#include <vector>
#include <algorithm>

using namespace std;

struct LowLink {
    int n;
    vector<vector<int>> g;
    vector<int> edge;
    vector<pair<int, int>> bridges;
    vector<bool> is_ap;

    // 0-base vertex
    LowLink(int n) : n(n), g(n), is_ap(n) {}

    void add_edge(int u, int v) {
        g[u].push_back((int)edge.size());
        edge.push_back(v);
        g[v].push_back((int)edge.size());
        edge.push_back(u);
    }

    void build() {
        int timer = 0;
        vector<int> dfn(n);
        vector<int> low(n);
        vector<int> idx(n);

        auto dfs = [&](int src) -> void {
            int root_child = 0;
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
                    } else if (eid != (parent_edge ^ 1)) {
                        low[cur] = min(low[cur], dfn[nbr]);
                    }
                } else {
                    st.pop_back();
                    if (parent_edge != -1) {
                        int parent = edge[parent_edge ^ 1];
                        low[parent] = min(low[parent], low[cur]);
                        if (low[cur] > dfn[parent]) {
                            bridges.emplace_back(parent, cur);
                        }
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

        for (int i = 0; i < n; i++) {
            if (!dfn[i]) {
                dfs(i);
            }
        }
    }
};
