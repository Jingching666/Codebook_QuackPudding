#include<iostream>
#include<vector>
#include<queue>
#define ll long long

using namespace std;

ll n,m,a,b,c;
vector<ll> ans;

vector<vector<pair<int,int>>> adj;
vector<ll> dijkstra(){
    using Qpair = pair<ll, int>;
    vector<ll> d(n+1, 1e18);
    priority_queue<Qpair, vector<Qpair>, greater<Qpair>> pq;
    d[1] = 0;
    pq.emplace(0,1);
    while(!pq.empty()){
        auto [u_dis, u] = pq.top();
        pq.pop();
        if(u_dis > d[u]) continue;
        for(auto [v, cost] : adj[u]){
            if(d[v] > d[u] + cost){
                d[v] = d[u] + cost;
                pq.emplace(d[v],v);
            }
        }
    }
    return d;
}
// find 1 to any point min dis
int main(){
    cin >> n >> m;
    adj.resize(n+1);
    for(int i=0;i<m;i++){
        cin >> a >> b >> c;
        adj[a].push_back({b,c});
    }
    ans = dijkstra();
    for(int i=1;i<=n;i++) cout << ans[i] << " \n"[i==n];
}
