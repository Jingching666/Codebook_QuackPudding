#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

int n,W;
vector<int> weight;
vector<pair<int,int>> dp;

pair<int,int> dfs(int used){
    if(dp[used].first != 1e9) return dp[used];
    bool all_false = used == 0;
    if(all_false) return dp[used] = {0,0};

    int ans = 1e9;
    int w = 2e9 + 2;
    for(int i=0;i<n;i++){
        if(((used & (1 << i)) == 0) ) continue;
        used ^= 1 << i;
        auto [num, pre_w] = dfs(used);
        pre_w += weight[i];
        if(pre_w > W) {
            num++;
            pre_w = weight[i];
        }

        if(num <= ans) {
            w = min(w,pre_w);
            ans = num;
        }
        used ^= 1 << i;
    }
    return dp[used] = {ans, w};
}

int main(){
    cin >> n >> W;
    weight.resize(n);
    dp.resize(1 << n, {1e9,2e9 + 2});
    for(int i=0;i<n;i++) cin >> weight[i];
    int u = (1 << n) - 1;
    cout << dfs(u).first + 1 << endl;
}
