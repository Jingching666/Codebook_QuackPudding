#include<iostream>
#include<vector>
#include<set>
#include<algorithm>
// greedy
using namespace std;

struct cmp{
    bool operator()(const pair<int,int>&l, const pair<int,int>&r) const{
        if(l.second == r.second) return l.first < r.first;
        return l.second < r.second;
    }
};

int n,k,a,b,ans;
multiset<pair<int,int>,cmp> movies;
multiset<int> people;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin >> n >> k;
    for(int i=0;i<n;i++){
        cin >> a >> b;
        movies.insert({a,b});
    }
    for(int i=0;i<k;i++){
        people.insert(0);
    }
    for(auto [u,v] :movies){
       auto ite = people.upper_bound(u);
       if(ite == people.begin()) continue;
       ite = prev(ite);
       if(ite != people.end()){
            ans++;
            people.erase(ite);
            people.insert(v);
       }
    }
    cout << ans;
}
