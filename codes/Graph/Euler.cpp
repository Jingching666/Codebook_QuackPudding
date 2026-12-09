#include <vector>
#include <algorithm>

using namespace std;

struct Euler {
    int n;
    int m;
    bool directed;
    vector<vector<pair<int, int>>> adj;

    // 0-base vertex
    Euler(int n, bool directed) : n(n), m(0), directed(directed), adj(n) {}

    void add_edge(int u, int v) {
        adj[u].emplace_back(v, m);
        if (!directed) {
            adj[v].emplace_back(u, m);
        }
        m++;
    }

    // check the degrees before calling:
    //   undirected: all even (circuit), or only src and the end are odd (path)
    //   directed: in == out (circuit), or out - in is 1 at src, -1 at the end (path)
    // then the result is valid iff its size is m + 1
    vector<int> run(int src) {
        vector<bool> used(m);
        vector<int> path;
        vector<int> idx(n);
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

        reverse(path.begin(), path.end());
        return path;
    }
};
