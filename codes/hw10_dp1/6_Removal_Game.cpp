#include<iostream>
#include<vector>
#include<string>
#include<algorithm>

using namespace std;

int n,a;
vector<long long> g;
long long dp[5002][5002];
long long prefix[5002];

int main(){
    cin >> n;
    for(int i=0;i<n;i++){
        cin >> a;
        prefix[i+1] = prefix[i] + a;
        g.push_back(a);
    }

    for(int i=0;i<2;i++)
        for(int j=0;j<n;j++)
            dp[j][j] = g[j];

    for(int i=1;i<n;i++){ // 長度
        for(int j=0;j+i<n;j++){ // 目前
            dp[j][j+i] = max(g[j] + prefix[j+i+1] - prefix[j+1] - dp[j+1][j+i], g[j+i] + prefix[j+i] - prefix[j] - dp[j][j+i-1]);
        }
    }
    cout << dp[0][n-1];
}
