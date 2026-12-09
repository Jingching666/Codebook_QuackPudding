#include <vector>
#include <algorithm>

using namespace std;

struct SCC {
    int n;
    int scc_cnt;
    vector<vector<int>> adj;
    vector<int> comp;

    // 0-base vertex
    SCC(int n) : n(n), scc_cnt(0), adj(n), comp(n, -1) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
    }

    // comp: reverse topological order (edge u -> v: comp[u] >= comp[v])
    void build() {
        int timer = 0;
        vector<int> dfn(n);
        vector<int> low(n);
        vector<int> scc_st;
        vector<int> idx(n);

        auto dfs = [&](int src) -> void{
            vector<int> st;
            auto enter = [&](int v) -> void {
                dfn[v] = low[v] = ++timer;
                scc_st.push_back(v);
                st.push_back(v);
            };

            enter(src);
            while (!st.empty()) {
                int cur = st.back();

                if (idx[cur] < (int)adj[cur].size()) {
                    int nbr = adj[cur][idx[cur]++];
                    if (!dfn[nbr]) {
                        enter(nbr);
                    } else if (comp[nbr] == -1) {
                        low[cur] = min(low[cur], dfn[nbr]);
                    }
                } else {
                    st.pop_back();
                    if (!st.empty()) {
                        low[st.back()] = min(low[st.back()], low[cur]);
                    }

                    if (low[cur] == dfn[cur]) {
                        int v;
                        do {
                            v = scc_st.back();
                            scc_st.pop_back();
                            comp[v] = scc_cnt;
                        } while (v != cur);
                        scc_cnt++;
                    }
                }
            }
        };

        for (int i = 0; i < n; i++) {
            if (!dfn[i]) {
                dfs(i);
            }
        }
    }
};
