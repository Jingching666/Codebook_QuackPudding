#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;
const int mod = 1e9 + 7;
int n,a,b;
vector<vector<int>> adj;
vector<vector<long long>> dp;
// A Tree
// no Two adj Black
// 塗色方法數
long long dfs(int num, int color, int parent = -1){ // 0 black , 1 white
    if(dp[color][num] != 0) return dp[color][num];

    long long sum = 1;

    for(auto &v : adj[num]){
        if(v == parent) continue;
        if(color == 1) sum = (sum * (dfs(v,0,num) + dfs(v,1,num))) %mod;
        else sum = (sum * dfs(v,1,num) )% mod;
    }
    return dp[color][num] = sum;
}

int main(){
    cin >> n;
    adj.resize(n+1);
    dp = vector<vector<long long>>(2, vector<long long>(n+1,0));

    for(int i=0;i<n-1;i++){
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    cout << (dfs(1,0) + dfs(1,1)) % mod;
}
