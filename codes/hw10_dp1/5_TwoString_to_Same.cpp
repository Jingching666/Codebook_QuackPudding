#include<iostream>
#include<vector>
#include<string>
#include<algorithm>

using namespace std;

string a,b;
int dp[5002][5002];

int main(){
    cin >> a >> b;
    for(int i=0;i<=a.size();i++){
        for(int j=0;j<=b.size();j++){
            if(i==0) dp[i][j] = j;
            else if(j==0) dp[i][j] = i;
            else dp[i][j] = -1;
        }
    }

    for(int i=1;i<=a.size();i++){
        for(int j=1;j<=b.size();j++){
            if(a[i-1] == b[j-1]) dp[i][j] = dp[i-1][j-1];
            else{
                dp[i][j] = min(dp[i-1][j-1], min(dp[i-1][j],dp[i][j-1])) + 1;
            }
        }
    }

    cout << dp[a.size()][b.size()];
}
