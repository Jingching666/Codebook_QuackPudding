#include <vector>
#include <algorithm>
#include <queue>

using namespace std;
using ll = long long;

struct MCMF {
    struct Edge {
        int to;
        int cost;
        ll cap;
        ll flow;

        Edge(int to, int cost, ll cap, ll flow) : to(to), cost(cost), cap(cap), flow(flow) {}
    };

    int n;
    vector<vector<int>> g;
    vector<Edge> edge;
    vector<ll> dist;
    vector<int> prv_edge;
    ll min_cost;

    MCMF(int n) : n(n), g(n) {}

    void add_edge(int u, int v, ll capacity, int cost) {
        g[u].push_back((int)edge.size());
        edge.emplace_back(v, cost, capacity, 0);
        g[v].push_back((int)edge.size());
        edge.emplace_back(u, -cost, 0, 0);
    }

    ll max_flow(int src, int sink, ll limit = 4e18) {
        auto spfa = [&]() -> bool {
            vector<ll>(n, 4e18).swap(dist);
            vector<int>(n, -1).swap(prv_edge);
            queue<int> q;
            vector<bool> inq(n);
            q.push(src);
            inq[src] = true;
            dist[src] = 0;

            while (!q.empty()) {
                int cur = q.front();
                q.pop();
                inq[cur] = false;

                for (auto eid : g[cur]) {
                    int nbr = edge[eid].to;
                    ll remain = edge[eid].cap - edge[eid].flow;
                    int cost = edge[eid].cost;

                    if (remain > 0 && dist[cur] + cost < dist[nbr]) {
                        dist[nbr] = dist[cur] + cost;
                        prv_edge[nbr] = eid;
                        if (!inq[nbr]) {
                            q.push(nbr);
                            inq[nbr] = true;
                        }
                    }
                }
            }

            return dist[sink] < 4e18;
        };

        ll ret = 0;
        min_cost = 0;
        while (limit && spfa()) {
            ll f = limit;
            for (int cur = sink; cur != src; cur = edge[prv_edge[cur] ^ 1].to) {
                int eid = prv_edge[cur];
                f = min(f, edge[eid].cap - edge[eid].flow);
            }
            for (int cur = sink; cur != src; cur = edge[prv_edge[cur] ^ 1].to) {
                int eid = prv_edge[cur];
                edge[eid].flow += f;
                edge[eid ^ 1].flow -= f;
            }

            ret += f;
            min_cost += f * dist[sink];
            limit -= f;
        }

        return ret;
    }
};
