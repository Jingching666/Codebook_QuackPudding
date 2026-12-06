#include <vector>
#include <algorithm>
#include <queue>

using namespace std;
using ll = long long;

struct Dinic {
    struct Edge {
        int to;
        ll cap;
        ll flow;

        Edge(int to, ll cap, ll flow) : to(to), cap(cap), flow(flow) {}
    };

    int n;
    vector<vector<int>> g;
    vector<Edge> edge;
    vector<int> level;
    
    // 0-base vertex
    Dinic(int n) : n(n), g(n) {}

    void add_edge(int u, int v, ll c) {
        g[u].push_back((int)edge.size());
        edge.emplace_back(v, c, 0);
        g[v].push_back((int)edge.size());
        edge.emplace_back(u, 0, 0);
    }

    ll max_flow(int src, int sink) {
        auto bfs = [&]() -> bool {
            vector<int>(n, -1).swap(level);
            queue<int> q;
            q.push(src);
            level[src] = 0;

            while (!q.empty()) {
                int cur = q.front();
                q.pop();

                for (auto eid : g[cur]) {
                    int nbr = edge[eid].to;
                    ll remain = edge[eid].cap - edge[eid].flow;

                    if (remain > 0 && level[nbr] == -1) {
                        q.push(nbr);
                        level[nbr] = level[cur] + 1;
                    }
                }
            }

            return level[sink] >= 0;
        };

        vector<int> idx;
        auto dfs = [&](int cur, ll flow, auto&& dfs) -> ll {
            if (cur == sink) return flow;

            for (int& id = idx[cur]; id < (int)g[cur].size(); id++) {
                int eid = g[cur][id];
                int nbr = edge[eid].to;
                ll remain = edge[eid].cap - edge[eid].flow;

                if (remain > 0 && level[nbr] == level[cur] + 1) {
                    ll f = dfs(nbr, min(flow, remain), dfs);
                    if (f > 0) {
                        edge[eid].flow += f;
                        edge[eid ^ 1].flow -= f;
                        return f;
                    }
                }
            }

            return 0;
        };

        ll ret = 0;
        while (bfs()) {
            vector<int>(n).swap(idx);
            while (ll f = dfs(src, 4e18, dfs)) {
                ret += f;
            }
        }

        return ret;
    }

    // this has to be called after calling max_flow
    vector<pair<int, int>> min_cut() {
        vector<pair<int, int>> ret;

        for (int eid = 0; eid < (int)edge.size(); eid += 2) {
            int u = edge[eid ^ 1].to;
            int v = edge[eid].to;

            if (level[u] >= 0 && level[v] == -1) {
                ret.emplace_back(u, v);
            }
        }

        return ret;
    }
};
