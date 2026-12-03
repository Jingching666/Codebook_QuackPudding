#include<iostream>
#include<vector>
#include<set>
#include<map>
#include<algorithm>

using namespace std;

struct project{
    long long s,e,w;
    bool operator<(const project&b ) const{
        if(s == b.s && e == b.e) return w < b.w;
        else if(e ==  b.e) return s > b.s;
        return e < b.e;
    }
};

int n;
long long ans;

vector<project> total;
set<int> S;
map<int, long long> dp;

int main(){
    cin >> n;
    total.resize(n);
    for(int i=0;i<n;i++) cin >> total[i].s >> total[i].e >> total[i].w;
    sort(total.begin(), total.end());
    for(auto [s,e,w] : total){
        auto ite = dp.lower_bound(s);
        auto ite2 = dp.upper_bound(e);
        if(!dp.empty()) ite2 = prev(ite2); // pre big

        if(!dp.empty() && ite != dp.begin()){
            ite = prev(ite);
            //cout << *ite << " : " << s << " , " << e << endl;
            dp[e] = max(dp[ite->first] + w,dp[e]);
        }
        else{
            dp[e] = max(dp[e], w);
        }
        dp[e] = max(dp[e], dp[ite2->first]);
        if(dp[e] > ans) ans = dp[e];
    }
    cout << ans;
}

/*
4
1 3 5
2 3 6
3 4 9
4 5 5
*/
