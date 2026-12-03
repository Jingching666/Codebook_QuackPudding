#include<iostream>
#include<vector>
#include<queue>
#include<bitset>

using namespace std;

int n,m,a,b;
vector<int> out;
vector<bitset<50003>> ans;
vector<vector<int>> radj;
// A DAG(有向無環圖)
// Reachable nodes
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin >> n >> m;
    out.resize(n+1);
    radj.resize(n+1);
    ans.resize(n+1,0);
    for(int i=0;i<m;i++){
        cin >> a >> b;
        radj[b].push_back(a);
        out[a]++;
    }
    queue<int> q;
    for(int i=1;i<=n;i++) {
        ans[i].set(i);
        if(out[i] == 0) {
            q.push(i);
        }
    }
    while(!q.empty()){
        int now = q.front();
        q.pop();
        for(auto v : radj[now]){
            out[v]--;
            if(out[v] == 0) q.push(v);
            ans[v] |= ans[now];
        }
    }
    for(int i=1;i<=n;i++) cout << ans[i].count()<< " ";
}
