#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <queue>
#include <tuple>

using namespace std;
using ll = long long;

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(2 * m + 1);

    for (int i = 0; i < n; i++) {
        char sign1, sign2;
        int top1, top2;

        cin >> sign1 >> top1 >> sign2 >> top2;
        int n1 = (sign1 == '-' ? 0 : m) + top1;
        int y2 = (sign2 == '+' ? 0 : m) + top2;
        int n2 = (sign2 == '-' ? 0 : m) + top2;
        int y1 = (sign1 == '+' ? 0 : m) + top1;

        adj[n1].push_back(y2);
        adj[n2].push_back(y1);
    }

    int timer = 0;
    int scc_cnt = 0;
    vector<int> dfn(2 * m + 1);
    vector<int> low(2 * m + 1);
    vector<int> scc_st;
    vector<int> comp(2 * m + 1, -1);
    vector<int> idx(2 * m + 1);

    auto dfs = [&](int src) -> void {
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

    for (int i = 1; i <= 2 * m; i++) {
        if (!dfn[i]) {
            dfs(i);
        }
    }

    for (int i = 1; i <= m; i++) {
        if (comp[i] == comp[i + m]) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
    }

    for (int i = 1; i <= m; i++) {
        if (comp[i] < comp[i + m]) {
            cout << "+ ";
        } else {
            cout << "- ";
        }
    }
    cout << '\n';

    return 0;
}
