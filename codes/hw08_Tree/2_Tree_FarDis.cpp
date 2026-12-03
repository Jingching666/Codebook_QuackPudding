#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
 // Sol 2 R to L also is diameter

int n;
vector<vector<int>> adj;
vector<int> level;
vector<int> level_L;
int now;
int ans;
int L,R;

void dfs(int root, int parent = -1){
    if(root == NULL) return;
    if(parent > 0) level[root] = level[parent] + 1;
    else level[root] = 0;

    for(int i=0;i<adj[root].size();i++){
        if(adj[root][i] == parent) continue;
        dfs(adj[root][i], root);
    }
}
int main(){
    cin >> n;
    adj = vector<vector<int>>(n+1);
    level.resize(n+1,0);
    level_L.resize(n+1,0);
    for(int i=0;i<n-1;i++){
        int a,b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(1,-1);
    L = max_element(level.begin(), level.end()) - level.begin(); // 直徑一端
    dfs(L,-1);
    for(int i=0;i<=n;i++){
        level_L[i] = level[i];
    }

    R = max_element(level.begin(), level.end()) - level.begin(); // 直徑另一端
    dfs(R,-1);
    for(int i=1;i<=n;i++){
        cout << max(level[i], level_L[i]) << " ";
    }
}
