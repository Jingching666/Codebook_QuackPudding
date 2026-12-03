#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;
vector<long long> a;

struct Item{
    long long sum, MCS,Mpre, Mpost;
    Item(long long sum = 0) : sum(sum), MCS(max(sum,0LL)),Mpre(MCS), Mpost(MCS){}
    friend Item operator+(const Item &L, const Item &R) {
        Item res(L.sum + R.sum);
        res.MCS = max({L.MCS, R.MCS, L.Mpost + R.Mpre});
        res.Mpre = max(L.Mpre, L.sum + R.Mpre);
        res.Mpost = max(R.Mpost, R.sum + L.Mpost);
        return res;
    }
};

struct SEG{
    vector<Item> seg;
    int n;
    void init(int _n){
        n = _n;
        seg.resize(4*n+4);
        build(1,n);
    }
    void pull(int id){
        seg[id] = seg[id*2] + seg[id*2 + 1];
    }
    void build(int l,int r, int id = 1){
        if(l == r){
            seg[id] = Item(a[l]);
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
            seg[id] = Item(a[l]);
            return;
        }
        int m = (l+r)/2;
        modify(p, l, m, id*2);
        modify(p,m+1,r,id*2+1);
        pull(id);
    }
    Item query(int target, int l, int r, int id=1){

    }
};
int N,M,idx,b;

int main(){
    cin >> N >> M;
    a.resize(N+1);
    SEG s;
    for(int i=1;i<=N;i++) cin >> a[i];
    s.init(N);
    while(M--){
        cin >> idx >> b;
        a[idx] = b;
        s.modify(idx, 1, N);
        cout << s.seg[1].MCS << endl;
    }
}
