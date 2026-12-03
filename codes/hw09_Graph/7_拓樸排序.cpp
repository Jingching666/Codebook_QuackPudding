#include<iostream>
#include<vector>
#include<queue>

using namespace std;

int n,m,a,b;
vector<vector<int>> adj;
vector<int> in;
vector<int> ans;

int main(){
    cin >> n >> m;
    in.resize(n+1);
    adj.resize(n+1);
    for(int i=0;i<m;i++){
        cin >> a >> b;
        adj[a].push_back(b);
        in[b]++;
    }
    queue<int> q;
    // in degree = 0的開始
    for(int i=1;i<=n;i++){
        if(in[i]==0) q.emplace(i);
    }

    while(!q.empty()){
        int now = q.front();
        q.pop();
        ans.push_back(now);
        for(auto &v : adj[now]){ // 拔點
            in[v]--;
            if(in[v] == 0) q.emplace(v);
        }
    }
    if(ans.size() == n){
        for(int i=0;i<ans.size();i++) cout << ans[i] << " \n"[i==n];
    }
    else cout << "IMPOSSIBLE\n";
}
