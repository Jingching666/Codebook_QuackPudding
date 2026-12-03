#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

int n,p,q,ans;
vector<pair<int,int>> a;
vector<int> b;
int dp[100009];

void dfs(int i){

}

int main(){
    cin >> n;
    for(int i=0;i<n;i++){
        cin >> p >> q;
        a.push_back({p,q});
    }
    sort(a.begin(),a.end());

    vector<int> tail;
    tail.push_back(-a[0].second);

    for(int i=1;i<n;i++){
        auto ite = lower_bound(tail.begin(), tail.end(), -a[i].second);
        if(ite == tail.end()) tail.push_back(-a[i].second);
        else *ite = -a[i].second;
    }

    cout << tail.size();
}
