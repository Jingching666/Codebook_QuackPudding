#include<iostream>
#include<vector>

using namespace std;

vector<vector<int>> adj;
vector<int> color;
int n,m,a,b;
int ans = 1;

void dfs(int now,int c){
    //cout << now << " , " << c << endl;
    if(color[now] != 0 && color[now] != c) ans = 0;
    else if(color[now] != 0) return;
    if(!ans) return;
    color[now] = c;
    for(auto &v : adj[now]){
        dfs(v, -c);
    }
}

int main(){
    cin >> n >> m;
    color.resize(n+1);
    adj.resize(n+1);
    while(m--){
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    for(int i=1 ; i<=n;i++){
        if(!color[i]) dfs(i, 1);
    }
    if(!ans) cout << "MANY\n";
    else{
        for(int i=1;i<=n;i++) cout << ( color[i] == 1 ? 1 : 2 ) << " \n"[i==n];
    }
}
