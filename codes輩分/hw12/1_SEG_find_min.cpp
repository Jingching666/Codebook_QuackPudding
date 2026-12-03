#include<iostream>
#include<vector>
#include<algorithm>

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
        seg[id] = min(seg[id*2], seg[id*2 + 1]);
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
    pair<long long,int> query(int ql,int qr, int l, int r, int id=1){
        if(qr < l || r < ql){
            return {2e9,2e9}; // not
        }
        if(ql <= l && r <= qr) return seg[id];
        int m = (l + r) / 2; // recursion
        return min(query(ql,qr,l,m,id*2), query(ql,qr,m+1,r,id*2 + 1));
    }
};
int N,Q;
int type,c,d;
int main(){
    SEG s;
    cin >> N >> Q;
    a.resize(N+1);
    for(int i=1;i<=N;i++) cin >> a[i];
    s.init(N);
    while(Q--){
        cin >> type >> c >> d;
        if(type == 1) {
            a[c] = d;
            s.modify(c,1,N);
        }
        else {
            cout << s.query(c,d,1,N).first << "\n";
        }
    }
}
