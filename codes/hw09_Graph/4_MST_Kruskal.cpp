#include<iostream>
#include<vector>
#include<queue>
#include<algorithm>
#define ll long long

using namespace std;

struct DS{
    vector<ll> p;
    int n;
    DS(int n){
        p.resize(n+1);
        for(int i=0;i<=n;i++) p[i] = i;
    }
    int get_root(int a){
        if(p[a] == a) return a;
        int root = get_root(p[a]);
        p[a] = root;
        return root;
    }
    bool same(int a,int b){
        return get_root(a) == get_root(b);
    }
    void Union(int a,int b){
        p[get_root(a)] = get_root(b);
    }
};

struct Edge{
    int u,v;
    ll cost;
    bool operator<(const Edge& other) const{
        return cost < other.cost;
    }
};

ll n,m,a,b,c,ans;

vector<Edge> E;

void MST(){
    sort(E.begin(),E.end());
    DS s(n);
    int cnt = 0;

    for(auto &e : E){
        if(s.same(e.u,e.v)) continue;
        s.Union(e.u, e.v);
        ans += e.cost;
        if(++cnt == n-1) return;
    }
    ans = -1;
    cout << "IMPOSSIBLE";
}

int main(){
    cin >> n >> m;
    E.resize(m);
    for(int i=0;i<m;i++){
        cin >> E[i].u >> E[i].v >> E[i].cost;
    }
    MST();
    if(ans != -1) cout << ans << "\n";
}

