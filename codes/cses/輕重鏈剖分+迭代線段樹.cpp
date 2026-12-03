//find min val in path between a b
#include <iostream>
#include <vector>
using namespace std;

const long long MAXN=250000;
long long n, q, t, a, b;
vector<vector<int>> Adj;
vector<int> Val, Parent, Siz, HeavyChild, Level;
vector<int> Arr;
vector<int> Top, Idx;

//iterative segment tree
int seg[2 * MAXN];
void build(){
    for(int i = 0; i < n; i++)
        seg[n+i] = Arr[i];
    for(int i = n-1; i >= 1; i--)
        seg[i] = max(seg[i*2], seg[i*2+1]);
}
void update(int p, int val){
    p += n;
    seg[p] = val;
    while(p > 1){
        p /= 2;
        seg[p] = max(seg[p*2], seg[p*2+1]);
    }
}
int query(int l, int r){
    int ans = 0;
    l += n;
    r += n;
    while(l <= r){
        if(l % 2 == 1)
            ans = max(ans, seg[l++]);
        if(r % 2 == 0)
            ans = max(ans, seg[r--]);
        l /= 2;
        r /= 2;
    }
    return ans;
}

//decomposition
void find_heavy_child(int u, int l){
    Siz[u] = 1;
    HeavyChild[u] = -1;
    Level[u] = l;
    for(auto v: Adj[u]){
        if(v==Parent[u])    continue;
        Parent[v] = u;
        find_heavy_child(v, l+1);
        if(HeavyChild[u]==-1 || Siz[v] > Siz[HeavyChild[u]])
            HeavyChild[u] = v;
        Siz[u] += Siz[v];
    }
}
void build_link(int u, int link_top){
    Arr.emplace_back(Val[u]);
    Idx[u] = Arr.size()-1;
    Top[u] = link_top;
    if(HeavyChild[u]==-1)
        return;
    build_link(HeavyChild[u], link_top);
    for(auto v: Adj[u]){
        if(v==HeavyChild[u] || v==Parent[u])
            continue;
        build_link(v, v);
    }
}
int getLCA(int a, int b){   //query max on path a b
    int Ta = Top[a], Tb = Top[b];
    int ret = 0;
    while(Ta!=Tb){
        if(Level[Ta]<Level[Tb]){
            ret = max(ret, query(Idx[Tb], Idx[b]));
            b = Parent[Tb];
            Tb = Top[b];
        }else{
            ret = max(ret, query(Idx[Ta], Idx[a]));
            a = Parent[Ta];
            Ta = Top[a];
        }
    }
    if(Level[a]>Level[b])
        swap(a, b);
    ret = max(ret, query(Idx[a], Idx[b]));
    return ret;
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    cin>>n>>q;
    Val.assign(n+1, 0);
    Parent.assign(n+1, 0);
    Siz.assign(n+1, 0);
    HeavyChild.assign(n+1, 0);
    Level.assign(n+1, 0);
    Idx.assign(n+1, 0);
    Top.assign(n+1, 0);
    Adj.assign(n+1, vector<int>());
    for(int i=1; i<=n; i++){
        cin>>Val[i];
    }
    for(int i=1; i<n; i++){
        cin>>a>>b;
        Adj[a].emplace_back(b);
        Adj[b].emplace_back(a);
    }

    find_heavy_child(1, 1);
    build_link(1, 1);
    build(); //seg

    while(q--){
        cin>>t>>a>>b;
        if(t==1){
            update(Idx[a], b);
        }else{
            cout<<getLCA(a, b)<<"\n";
        }
    }
}