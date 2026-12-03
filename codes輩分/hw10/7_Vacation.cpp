#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

int n;
long long dp[3][100009];
int g[3][100009];

void dfs(int now){
    if(now == n-1){
        for(int i=0;i<3;i++) dp[i][now] = g[i][now];
        return;
    }
    else{
        dfs(now+1);
        for(int i=0;i<3;i++){
            if(i==0) dp[i][now] = g[i][now] + max(dp[1][now+1],dp[2][now+1]);
            else if(i==1) dp[i][now] = g[i][now] + max(dp[0][now+1], dp[2][now+1]);
            else dp[i][now] = g[i][now] + max(dp[0][now+1], dp[1][now+1]);
        }
    }
}
int main(){
    cin >> n;
    for(int i=0;i<n;i++){
        cin >> g[0][i] >> g[1][i] >> g[2][i];
    }
    dfs(0);
    cout << max(dp[0][0],max(dp[1][0],dp[2][0]));
}
