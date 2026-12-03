#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

int n,a,b,ans;
vector<vector<int>> adj;
vector<int> sz;

void dfs(int root, int parent = -1){
    if(ans) return;
    int f = 1;
    sz[root] = 1;
    for(auto &v: adj[root]){
        if(v == parent) continue;
        dfs(v,root);
        if(sz[v] > n/2) f=0;
        sz[root] += sz[v];
    }
    if(f == 1 && !ans && n - sz[root] <= n/2) ans = root;
}

int main(){
    cin >> n;
    adj.resize(n+1);
    sz.resize(n+1);
    for(int i=0;i<n-1;++i){
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(1);
    cout << ans << "\n";
}
