#include<iostream>
#include<vector>

using namespace std;
vector<long long> a;
struct SEG{
    vector<pair<long long,int>> seg;
    int n;
    void init(int _n){
        n = _n;
        seg.resize(4*n+4);
        build(1,n);
    }
    void pull(int id){
        seg[id] = max(seg[id*2], seg[id*2 + 1]);
    }
    void build(int l,int r, int id = 1){
        if(l == r){
            seg[id] = {a[l],l};
            return;
        }
        int m = (l+r)/2;
        build(l,m,2*id);
        build(m+1,r,2*id + 1);
        pull(id);
    }
    void modify(int p, int l, int r,int id=1){
        if(p < l || p > r) return;
        if(l == r){
            seg[id] = {a[l],l};
            return;
        }
        int m = (l+r)/2;
        modify(p, l, m, id*2);
        modify(p,m+1,r,id*2+1);
        pull(id);
    }
    pair<long long,int> query(int target, int l, int r, int id=1){
        if(seg[id].first < target) return {2e9,2e9};
        if(l == r) return seg[id];
        int m = (l+r)/2;
        if(seg[id*2].first >= target) return query(target, l,m,id*2);
        else return query(target,m+1,r,id*2+1);
    }
};
int N,M;
int weight;
int main(){
    cin >> N >> M;
    a.resize(N+1);
    for(int i=1;i<=N;i++) cin >> a[i];
    SEG s;
    s.init(N);

    for(int i=0;i<M;i++){
        cin >> weight;
        auto [c, idx] = s.query(weight, 1,N);
        if(idx == 2e9) {
            cout << 0 << " ";
            continue;
        }
        cout << idx << " ";
        a[idx] -= weight;
        s.modify(idx,1,N);
    }
}
