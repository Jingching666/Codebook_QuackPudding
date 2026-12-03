#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

int n,a,b;
vector<vector<int>> adj;
vector<int> sz;
vector<long long> dis;
vector<int> level;
// cal root to all vertices by level
void dfs(int root, int parent = -1){
    if(parent == -1) level[root] = 0;
    else level[root] = level[parent]+1;
    dis[1] += level[root];
    sz[root] = 1;
    for(auto &v: adj[root]){
        if(v == parent) continue;
        dfs(v,root);
        sz[root] += sz[v];
    }
}
// Backtrack, this subtree -1, other + 1 dis
void cal(int root, int parent = -1){
    if(parent != -1){
        dis[root] = dis[parent] - sz[root] + n - sz[root];
    }
    for(auto &v: adj[root]){
        if(v == parent) continue;
        cal(v,root);
    }
}

int main(){
    cin >> n;
    adj.resize(n+1);
    sz.resize(n+1);
    dis.resize(n+1);
    level.resize(n+1);
    for(int i=0;i<n-1;++i){
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(1);
    cal(1);
    for(int i=1;i<=n;i++) cout << dis[i] << " \n"[i==n];
}
