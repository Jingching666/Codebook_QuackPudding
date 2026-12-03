#include<iostream>
#include<vector>
#include<set>
#include<map>
#include<algorithm>

using namespace std;

long long N,a;
vector<long long> slime;
vector<long long> prefix;
vector<vector<long long>> dp;

int main(){
    cin >> N;
    dp = vector<vector<long long>>(N+1,vector<long long>(N+1, 1e18));
    slime.resize(N+1);
    prefix.resize(N+1);
    for(int i=1;i<=N;i++){
        cin >> slime[i];
        dp[i][i] = 0;
        prefix[i] = prefix[i-1] + slime[i];
    }
    for(int len=1;len < N ; len++){
        for(int i=1;i+len<=N;i++){
            for(int j=0;j<len;j++){
                dp[i][i+len] = min(dp[i][i+len], dp[i][i+j] + dp[i+j+1][i+len] + prefix[i+j] - prefix[i-1] + prefix[i+len] - prefix[i+j]);
            }
        }
    }
    cout << dp[1][N];
}
