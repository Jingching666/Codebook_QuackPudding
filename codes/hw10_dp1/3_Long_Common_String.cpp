#include<iostream>
#include<vector>
#include<algorithm>
#include<string>

using namespace std;

string a,b;
int dp[3002][3002];
string ans;
int M_len;

int dfs(int p,int q){
    if(p >= a.size() || q >= b.size()) return 0;
    if(p < 0 || q < 0) return 0;
   // cout << p << " , " << q << " : " << dp[p][q] << endl;
    if(dp[p][q] != -1) return dp[p][q];
    // cout << p << " , " << q << " : " << dp[p][q] << endl;
    if(a[p] == b[q]) {
        if(dfs(p-1,q-1)+1 > M_len){
            M_len++;
            ans = ans + a[p];
        }
        return dp[p][q] = dfs(p-1,q-1) + 1;
    }
    else {
        if(dfs(p-1,q) >= dfs(p,q-1)) return dp[p][q] = dfs(p-1,q);
        else return dp[p][q] = dfs(p,q-1);
    }
}

int main(){
    cin >> a;
    cin >> b;
    ans = "";
    for(int i=0;i<=a.size();i++){
        for(int j=0;j<=b.size();j++){
            dp[i][j] = -1;
        }
    }


    dfs(a.size()-1,b.size()-1);

    ans = "";
    int i = a.size() - 1;
    int j = b.size() - 1;

    while (i >= 0 && j >= 0) {
        if (a[i] == b[j]) {
            ans += a[i];
            i--; j--;
        }
        else {
            int up = (i > 0 ? dp[i-1][j] : 0);
            int left = (j > 0 ? dp[i][j-1] : 0);

            if (up >= left) i--;
            else j--;
        }
    }
    reverse(a.begin(),a.end());
    cout << ans;
}
