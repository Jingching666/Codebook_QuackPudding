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
    }

    int timer = 0;
    int scc_cnt = 0;
    vector<int> dfn(n + 1);
    vector<int> low(n + 1);
    vector<int> scc_st;
    vector<int> comp(n + 1, -1);
    vector<int> idx(n + 1);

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

    for (int i = 1; i <= n; i++) {
        if (!dfn[i]) {
            dfs(i);
        }
    }

    cout << scc_cnt << '\n';
    for (int i = 1; i <= n; i++) {
        cout << comp[i] + 1 << ' ';
    }
    cout << '\n';

    return 0;
}
