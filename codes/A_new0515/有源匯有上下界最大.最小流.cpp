class Flow_with_Demands {
    int n;
    Graph G;
    vector<long long> in_out_diff;
    bool is_builded = false; // 用來檢查函數呼叫順序出錯
    long long expected_balance_flow = 0;
    pair<long long, bool> flow_with_source_sink(int s, int t);
public:
    Flow_with_Demands(int n) : n(n), G(n + 2), in_out_diff(n + 3, 0) {}
    void add_edge(int u, int v, long long demand, long long capacity);
    void build();
    bool check_feasible_flow();
    pair<long long, bool> max_flow(int s, int t);
    pair<long long, bool> min_flow(int s, int t);
};
// 假設都是有向邊
void Flow_with_Demands::add_edge(int u, int v, long long demand,
        long long capacity) {
    assert(is_builded == false);
    G.add_edge(u, v, capacity - demand, true); // 加邊至差網路
    in_out_diff[u] -= demand;
    in_out_diff[v] += demand;
}

// 將下界網路的資訊加入至差網路
void Flow_with_Demands::build() {
    assert(is_builded == false);
    is_builded = true;
    int super_s = n + 1, super_t = n + 2;
    for (int i = 0; i <= n; i++) {
      if (in_out_diff[i] > 0) // in > out
        G.add_edge(super_s, i, in_out_diff[i], true),
            expected_balance_flow += in_out_diff[i];
      if (in_out_diff[i] < 0) // in < out
        G.add_edge(i, super_t, -in_out_diff[i], true);
    }
}
bool Flow_with_Demands::check_feasible_flow() {
    assert(is_builded == true);
    int super_s = n + 1, super_t = n + 2;
    Dinic dinic(G);
    return expected_balance_flow == dinic.max_flow(super_s, super_t);
}
pair<long long, bool> Flow_with_Demands::flow_with_source_sink(int s, int t) {
    assert(is_builded == true);
    auto inf_edge = G.Edges.size();
    G.add_edge(t, s, LLONG_MAX, true);
    if (check_feasible_flow() == false)
    return {0, false};
    long long current_feasible_flow = G.Edges[inf_edge].flow;
    G.Edges[inf_edge].flow = G.Edges[inf_edge].residual = 0;
    G.Edges[inf_edge ^ 1].flow = G.Edges[inf_edge ^ 1].residual = 0;
    return {current_feasible_flow, true};
}
pair<long long, bool> Flow_with_Demands::max_flow(int s, int t) {
    auto [current_feasible_flow, success] = flow_with_source_sink(s, t);
    if (success == false)
        return {0, false};
    Dinic dinic(G);
    return {current_feasible_flow + dinic.max_flow(s, t, false), true};
}
pair<long long, bool> Flow_with_Demands::min_flow(int s, int t) {
    auto [current_feasible_flow, success] = flow_with_source_sink(s, t);
    if (success == false)
        return {0, false};
    Dinic dinic(G);
    return {current_feasible_flow - dinic.max_flow(t, s, false), true};
}

struct Edge {
    int v, next;
    long long cap, flow, residual;
    Edge(int v, int next, long long cap)
        : v(v), next(next), cap(cap), flow(0), residual(cap) {}
};
struct Graph {
    int n;
    vector<int> Start;
    vector<Edge> Edges;
    Graph(int n) : n(n), Start(n + 1, -1) {}
    void add_edge(int u, int v, long long cap, bool directed = false);
    void add_flow(size_t eid, long long flow);
};
void Graph::add_edge(int u, int v, long long cap, bool directed = false) {
    Edges.emplace_back(v, Start[u], cap);
    Start[u] = Edges.size() - 1;
    Edges.emplace_back(u, Start[v], directed ? 0 : cap);
    Start[v] = Edges.size() - 1;
}
void Graph::add_flow(size_t eid, long long flow) {
    Edges[eid].flow += flow;
    Edges[eid ^ 1].flow -= flow;
    Edges[eid].residual -= flow;
    Edges[eid ^ 1].residual += flow;
}

class Dinic {
    Graph &G;
    vector<int> Level;
    vector<int> CurrentArc; // To avoid reconsidering already saturated edges
    bool bfs(int source, int sink);
    long long dfs(int u, int sink, long long cur_flow = LLONG_MAX);
    public:
    Dinic(Graph &G) : G(G) {}
    long long max_flow(int source, int sink, bool clean = true);
};
bool Dinic::bfs(int source, int sink) {
    CurrentArc = G.Start; // 設定當前弧
    Level.assign(G.n + 1, 0);
    queue<int> Q;
    Q.emplace(source), Level[source] = 1;
    while (Q.size()) {
        int u = Q.front(); Q.pop();
        for (int i = G.Start[u]; ~i; i = G.Edges[i].next) {
            auto &edge = G.Edges[i];
            if (Level[edge.v] || edge.residual == 0) continue;
            Q.emplace(edge.v), Level[edge.v] = Level[u] + 1;
            if (edge.v == sink) return true;
        }
    }
    return false;
}
long long Dinic::dfs(int u, int sink, long long cur_flow) {
    if (u == sink || cur_flow == 0) return cur_flow;
    long long f = 0, total_flow = 0;
    for (int &i = CurrentArc[u]; ~i; i = G.Edges[i].next) { // 當前弧優化
        auto &edge = G.Edges[i];
        if (Level[edge.v] == Level[u] + 1 && edge.residual) {
            if ((f = dfs(edge.v, sink, min(cur_flow, edge.residual)))) {
                G.add_flow(i, f);
                total_flow += f;
                if ((cur_flow -= f) == 0) break; // 當前弧優化不可以拿掉這個 break
            }
        }
    }
    if (total_flow == 0) Level[u] = 0; // 炸點優化
    return total_flow;
}
long long Dinic::max_flow(int source, int sink, bool clean) {
    if (clean) {
        for (auto &edge : G.Edges) {
          edge.flow = 0;
          edge.residual = edge.cap;
        }
    }
    long long total_flow = 0;
    while (bfs(source, sink)) {
      while(auto f = dfs(source, sink))
        total_flow += f;
    }
    return total_flow;
}