// Centroid Decomposition 點分治
// 統計距離 <= K 的路徑數量
// Time: O(n log^2 n), Space: O(n)
// 1-indexed，加權無向樹

#include<bits/stdc++.h>
using namespace std;
using ll = long long;

ll K;
vector<vector<pair<int,int>>> Tree;
vector<int> sz;
vector<bool> vis;

// 計算 component 的大小
int getSize(int u, int parent){
    sz[u] = 1;
    for(auto [v,cost] : Tree[u]){
        if(v == parent || vis[v]) continue;
        sz[u] += getSize(v,u);
    }
    return sz[u];
}

// 尋找樹重心
pair<int,int> tree_centroid(int u, int parent, int total){
    sz[u] = 1;
    pair<int,int> ans(INT_MAX,-1);
    int max_size = 0;

    for(auto [v,cost] : Tree[u]){
        if(v == parent || vis[v]) continue;
        ans = min(ans,tree_centroid(v,u,total));
        sz[u] += sz[v];
        max_size = max(max_size,sz[v]);
    }

    max_size = max(max_size,total-sz[u]);
    return min(ans,make_pair(max_size,u));
}

// 收集所有節點到重心的距離
void dfs(int u, int parent, ll d, vector<ll> &dist){
    dist.push_back(d);

    for(auto [v,cost] : Tree[u]){
        if(v == parent || vis[v]) continue;
        dfs(v,u,d+cost,dist);
    }
}

// 計算 dist[i]+dist[j] <= K 的數對數量
ll cal(int u, ll d){
    vector<ll> dist;
    dfs(u,-1,d,dist);
    sort(dist.begin(),dist.end());

    ll ans = 0;
    int l = 0, r = (int)dist.size()-1;

    while(l < r){
        if(dist[l]+dist[r] <= K){
            ans += r-l;
            l++;
        }
        else r--;
    }
    return ans;
}

// 點分治
ll centroid_decomposition(int u, int total){
    int center = tree_centroid(u,-1,total).second;

    ll ans = cal(center,0);
    vis[center] = true;

    for(auto [v,cost] : Tree[center]){
        if(vis[v]) continue;

        ans -= cal(v,cost);
        ans += centroid_decomposition(v,getSize(v,-1));
    }
    return ans;
}

// 統計距離 <= k 的路徑數量
ll countPath(int n, ll k){
    K = k;
    sz.assign(n+1,0);
    vis.assign(n+1,false);
    return centroid_decomposition(1,n);
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int n;
    ll k1,k2;
    cin >> n >> k1;

    Tree.resize(n+1);

    for(int i=0;i<n-1;i++){
        int u,v,w;
        cin >> u >> v >> w;

        Tree[u].push_back({v,w});
        Tree[v].push_back({u,w});
    }

    cout << countPath(n,k1);
}