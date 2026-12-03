#include<iostream>
#include<vector>
#include<set>
#include<queue>
#include<algorithm>
#include<deque>
#include<string>

using namespace std;
int n,m,q,t;
string s;

struct Node{
    long long data;
    long long tagA;
};
struct SEG{
    Node seg[4*500002];
    int n;
    void init(int _n){
        n = _n;
        build(1,n);
    }
    void build(int l,int r,int id=1){
        if(l == r){
            seg[id] = {0,0};
            return;
        }
        int m = (l+r)/2;
        build(l,m,id*2);
        build(m+1,r,id*2 + 1);
        pull(l,r,id);
    }
    long long get_val(int l,int r,int id){
        return seg[id].tagA + seg[id].data;
    }
    void pull(int l,int r,int id){
        int m = (l+r)/2;
        seg[id].data = min(get_val(l,m,id*2), get_val(m+1,r,id*2 + 1));
    }
    void push(int l,int r,int id){
        seg[id].data = get_val(l,r,id);
        if(l != r){
            seg[id*2].tagA += seg[id].tagA;
            seg[id*2 + 1].tagA += seg[id].tagA;
        }
        seg[id].tagA = 0;
    }
    void Add_interval(int ql, int qr, int val, int l, int r,int id = 1){
        if(qr < l || r < ql) return;
        if(ql <= l && r <= qr){
            seg[id].tagA += val;
            return;
        }

        push(l,r,id); // push before cut
        int m = (l+r) / 2;
        Add_interval(ql,qr,val,l,m,id*2);
        Add_interval(ql,qr,val,m+1,r,id*2 + 1);
        pull(l,r,id);
    }

    long long query(int ql,int qr,int l,int r,int id = 1){
        if(qr < l || r < ql) return 1e9;
        if(ql <= l && r <= qr) return get_val(l,r,id);
        push(l,r,id);
        // recursive
        int m = (l+r) / 2;
        return min(query(ql,qr,l,m,id*2) , query(ql,qr,m+1,r,id*2 + 1));
    }
};

SEG seg;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin >> n;
    cin >> s;

    seg.init(n);

    for(int i=0;i<n;i++){
        if(s[i] == 'A') seg.Add_interval(i+1, n,1, 1,n);
        else seg.Add_interval(i+1, n, -1, 1,n);
    }

    cin >> q;
    while(q--){
        //cout << "q = " << q << "\n";
        int type, l , r;
        char c;
        cin >> type >> l;
        if(type == 1){
            cin >> c;
            if(c == s[l-1]){
                continue;
            }
            else{
                if(c == 'A'){
                    s[l-1] = 'A';
                    seg.Add_interval(l, n, 2, 1,n);
                }
                else{
                    s[l-1] = 'B';
                    seg.Add_interval(l, n, -2, 1,n);
                }
            }
        }
        else{
            cin >> r;
            // l ~ r , A >= B
            int f = 0;
            int bb = 0;
            if(l > 1) bb = seg.query(l-1,l-1,1,n);

            int rr = seg.query(l,r,1,n);

            if(rr < bb) cout << "No\n";
            else cout << "Yes\n";
        }
    }

    return 0;
}
