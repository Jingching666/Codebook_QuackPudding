//find the number of given paths containing each node
#include <iostream>
#include <vector>
#define int long long
using namespace std;
 
int n, u, v, q;
vector<vector<int>> p;
vector<vector<int>> adj;
vector<int> cnt;
vector<int> level;
//find parent
void dfs(int u, int l, int prt){
    level[u] = l;
    p[u][0] = prt;
    for(auto &v: adj[u]){
        if(v==prt)    continue;
        dfs(v, l+1, u);
    }
}
//least common ancestor
int find_anc(int a, int b){
    if(level[a]>level[b])   swap(a, b);
    int i=0;
    int l = level[b]-level[a];
    while(l){
        if(l&(1<<i)){
            b = p[b][i];
            l ^= (1<<i);
        }
        i++;
    }
    if(a==b){
        return a;
    }
    for(int k=20; k>=0; k--){
        if(p[a][k]!=p[b][k]){
            a = p[a][k];
            b = p[b][k];
        }
    }
    return p[a][0];
}
//sum paths
int calc(int u, int p){
    for(auto &v: adj[u]){
        if(v==p)    continue;
        cnt[u] += calc(v, u);
    }
    return cnt[u];
}
 
signed main(){
    cin>>n>>q;
    p.assign(n+1, vector<int>(25, 0));
    adj.assign(n+1, vector<int>());
    level.assign(n+1, 0);
    cnt.assign(n+1, 0);
 
    for(int i=2; i<=n; i++){
        cin>>u>>v;
        adj[u].emplace_back(v);
        adj[v].emplace_back(u);
    }
    p[1][0] = 0;    //node one's 2^0th ancestor
    dfs(1, 0, 0);
    // calc ancestor
    for(int i=1; i<=20; i++){
        for(int j=1; j<=n; j++){
            if(p[j][i-1]>0) p[j][i] = p[p[j][i-1]][i-1];
            else    p[j][i] = 0;
        }
    }
    while(q--){
        cin>>u>>v;
        int anc = find_anc(u, v);
        if(anc==u){
            cnt[v]++;
            cnt[p[u][0]]--;
        }else if(anc==v){
            cnt[u]++;
            cnt[p[v][0]]--;
        }else{
            cnt[u]++;
            cnt[v]++;
            cnt[p[anc][0]] --;
            cnt[anc] --;
        }
    }
    calc(1, 0);
    for(int i=1; i<=n; i++)
        cout<<cnt[i]<<" ";
    cout<<"\n";
}
