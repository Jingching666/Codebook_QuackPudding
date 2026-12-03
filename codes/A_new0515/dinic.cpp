#include<iostream>
#include<vector>
#include<queue>
#include<set>
#include<map>
#include<algorithm>
// dinic - MAX Flow
using namespace std;
using ll = long long;

struct Edge{
    ll v,next;
    ll cap, flow, res;
    Edge(ll v, ll next,ll cap) : v(v), next(next), cap(cap), flow(0), res(cap) {}
};

struct Net{
    ll n;
    vector<ll> start;
    vector<Edge> Edges; // Graph

    vector<ll> level;
    vector<ll> CurrentArc;
    
    Net(int n) : n(n), start(n+1, -1) {}
    void add_edge(ll u, ll v, ll cap, bool directed = false){
        Edges.emplace_back(v, start[u], cap);
        start[u] = Edges.size() - 1;
        Edges.emplace_back(u, start[v], directed ? 0 : cap);
        start[v] = Edges.size() - 1;
    }
    void add_flow(ll eid, ll flow){
        Edges[eid].flow += flow;
        Edges[eid^1].flow -= flow; // 反向邊
        Edges[eid].res -= flow;
        Edges[eid^1].res += flow;
    }
    
    vector<bool> vis;
    bool bfs(ll source, ll sink){
        // 建立level, 看能不能到 sink
        CurrentArc = start; // set 當前狐
        level.assign(n+1, 0);
        queue<ll> Q;
        Q.emplace(source), level[source] = 1;
        while(Q.size()){
            ll u = Q.front(); Q.pop();
            for(int i=start[u]; ~i ; i = Edges[i].next){
                auto &edge = Edges[i];
                if(level[edge.v] || edge.res == 0) continue;
                Q.emplace(edge.v);
                level[edge.v] = level[u] + 1;
                if(edge.v == sink) return true;
            }
        }
        return false;
    }
    ll dfs(ll u, ll sink, ll cur_flow = 2e18){
        if(u == sink || cur_flow == 0) return cur_flow;
        ll f = 0, total_flow = 0;
        for(ll &i = CurrentArc[u]; ~i ; i = Edges[i].next){ // take reference, Arc跟著i跑
            auto &edge = Edges[i];
            if(level[edge.v] == level[u] + 1 && edge.res){
                if( (f = dfs(edge.v, sink, min(cur_flow,edge.res))) ) {
                    add_flow(i,f);
                    total_flow += f;
                    if((cur_flow -= f) <= 0) break;
                }
            }
        }
        if(total_flow == 0) level[u] = 0; // 炸點優化
        return total_flow;
    }
    ll max_flow(ll s,ll t, bool clean){
        if (clean) {
            for (auto &edge : Edges) {
                edge.flow = 0;
                edge.res = edge.cap;
            }
        }
        ll total_flow = 0;
        while(bfs(s,t)){
            // 多次dfs, 利用CurrentArc避免重走
            while(auto f = dfs(s,t)) total_flow += f;
        }
        return total_flow;
    }
};


int main(){
    ll n,m;
    cin >> n >> m;
    Net net(n);
    for(int i=0;i<m;i++){
        ll u,v,cap;
        cin >> u >> v >> cap;
        net.add_edge(u,v,cap,true);
    }
    //cout << "ok\n";
    cout << net.max_flow(1,n,true) << "\n";

}

