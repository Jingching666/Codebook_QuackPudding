#include<iostream>
#include<vector>

using namespace std;
const int mod = 1e9 + 7;
long long dp[502][250 * 499 + 503]; // use 1 ~ N , sum == x 的方法數

int main(){
    int n;
    cin >> n;
    dp[1][1] = 1;
    for(int i=2;i<=n;i++){
        dp[i][i] = 1;
        for(int j=1;j< i*(i+1)/2 + 1; j++){
            dp[i][j] += dp[i-1][j];
            dp[i][j+i] += dp[i-1][j];
            if(dp[i][j] > mod) dp[i][j] %= mod;
            if(dp[i][j+i] > mod) dp[i][j+i] %= mod;
        }
    }

    if(n*(n+1) & 3) cout << 0; // no sol
    else cout << (dp[n][n*(n+1) / 4] * (mod + 1) / 2 )% mod; // 模反元素(費馬)
}
