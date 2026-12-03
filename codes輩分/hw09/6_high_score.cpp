#include<iostream>
#include<vector>
#include<queue>
#define ll long long

using namespace std;

struct Edge{
    ll u,v;
    ll cost;
};

int n,m;

vector<Edge> E;
vector<vector<ll>> adj;

bool relax(Edge e, vector<ll> &d){
    if(d[e.u] >= 1e18) return false;
    if(d[e.v] > d[e.u] + e.cost){
        //cout << d[e.v] << endl;
        d[e.v] = d[e.u] + e.cost;
        return true;
    }
    return false;
}
vector<ll> bell(int start){
    vector<ll> d(n+1, 1e18);
    d[start] = 0;
    for(int i=1; i<n;i++){
        bool update = false;
        for(auto &e : E){
            update |= relax(e,d);
        }

        if(i==n-1) {
            queue<ll> neg;
            for(auto &e : E){
                if (relax(e,d)) {
                    neg.emplace(e.u);
                }
            }
            if(neg.empty()) return d;
            else{
                vector<bool> vis(n+1,0);
                while(!neg.empty()){
                    int now = neg.front();
                    // cout << now << endl;
                    neg.pop();
                    if(now == n) return {};
                    if(vis[now] == true) continue;
                    vis[now] = true;
                    for(auto v : adj[now]){
                        neg.emplace(v);
                    }
                }
            }
        }
    }
    return d;
}

int main(){
    cin >> n >> m;
    adj.resize(n+1);
    E.resize(m);
    for(int i=0;i<m;i++){
        cin >> E[i].u >> E[i].v >> E[i].cost;
        E[i].cost *= -1;
        adj[E[i].u].push_back(E[i].v);
    }
    vector<ll> ans = bell(1);
    if(ans.size() == 0) cout << -1;
    else {
        cout << -ans[n];
    }
}
