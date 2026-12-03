#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

struct Node{
    long long data;
    long long tagA,tagS;
};

vector<long long> aa;

struct SEG{
    Node seg[4*2*100002];
    int n;
    void init(int _n){
        n = _n;
        build(1,n);
    }
    void build(int l,int r,int id=1){
        if(l == r){
            seg[id] = {aa[l],0,0};
            return;
        }
        int m = (l+r)/2;
        build(l,m,id*2);
        build(m+1,r,id*2 + 1);
        pull(l,r,id);
    }
    long long get_val(int l,int r,int id){
        if(seg[id].tagS != 0) return (r - l + 1)*seg[id].tagS;
        else return (r - l + 1)*seg[id].tagA + seg[id].data;
    }
    void pull(int l,int r,int id){
        int m = (l+r)/2;
        seg[id].data = get_val(l,m,id*2) + get_val(m+1,r,id*2 + 1);
    }
    void push(int l,int r,int id){
        seg[id].data = get_val(l,r,id);
        if(seg[id].tagS != 0){
            seg[id*2].tagS = seg[id].tagS;
            seg[id*2 + 1].tagS = seg[id].tagS;
            seg[id*2].tagA = 0;
            seg[id*2 + 1].tagA = 0;
        }
        else{
            if(seg[id*2].tagS != 0) seg[id*2].tagS += seg[id].tagA;
            else seg[id*2].tagA += seg[id].tagA;

            if(seg[id*2 + 1].tagS != 0) seg[id*2 + 1].tagS += seg[id].tagA;
            else seg[id*2 + 1].tagA += seg[id].tagA;
        }
        seg[id].tagA = 0;
        seg[id].tagS = 0;
    }
    void Add_interval(int ql, int qr, int val, int l, int r,int id = 1){
        if(qr < l || r < ql) return;
        if(ql <= l && r <= qr){
            if(seg[id].tagS == 0) seg[id].tagA += val;
            else seg[id].tagS += val;
            return;
        }

        push(l,r,id); // push before cut
        int m = (l+r) / 2;
        Add_interval(ql,qr,val,l,m,id*2);
        Add_interval(ql,qr,val,m+1,r,id*2 + 1);
        pull(l,r,id);
    }
    void set_interval(int ql, int qr, int val, int l, int r,int id = 1){
        // cout << "set\n";
        if(qr < l || r < ql) return;
        if(ql <= l && r <= qr){
            seg[id].tagS = val;
            seg[id].tagA = 0;
            return;
        }

        push(l,r,id); // push before cut
        int m = (l+r) / 2;
        set_interval(ql,qr,val,l,m,id*2);
        set_interval(ql,qr,val,m+1,r,id*2 + 1);
        pull(l,r,id);
    }
    long long query(int ql,int qr,int l,int r,int id = 1){
        if(qr < l || r < ql) return 0;
        if(ql <= l && r <= qr) return get_val(l,r,id);
        push(l,r,id);
        // recursive
        int m = (l+r) / 2;
        return query(ql,qr,l,m,id*2) + query(ql,qr,m+1,r,id*2 + 1);
    }
};

int N,Q;
int type,a,b,x;

int main(){
    cin >> N >> Q;
    aa.resize(N+1);
    for(int i=1;i<=N;i++) cin >> aa[i];
    SEG s;
    s.init(N);
    while(Q--){
        cin >> type >> a >> b;
        if(type == 1){
            cin >> x;
            s.Add_interval(a,b,x,1,N);
        }
        else if(type == 2){
            cin >> x;
            s.set_interval(a,b,x,1,N);
        }
        else{
            cout << s.query(a,b,1,N) << "\n";
        }
    }
    // for(int i=1;i<=N;i++) cout << s.query(i,i,1,N) << " ";
}
