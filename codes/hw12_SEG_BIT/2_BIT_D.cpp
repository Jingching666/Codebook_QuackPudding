#include<iostream>
#include<vector>

using namespace std;

long long lowbit(int x){
    return x & -x;
}

struct BIT{
    vector<long long> bit;
    int n;
    void init(int _n){
        n = _n;
        bit.resize(n+1,0);
    }
    long long query(int x) const {
        long long sum = 0;
        for(; x; x -= lowbit(x)) sum += bit[x];
        return sum;
    }
    void modify(int x, long long val){
        for(; x <= n; x += lowbit(x)){
            bit[x] += val;
        }
    }
};

long long N,Q;
long long type,a,b,u,k;

int main(){
    cin >> N >> Q;
    BIT D,xD;
    D.init(N);
    xD.init(N);

    for(int i=1;i<=N;i++){
        cin >> a;
        D.modify(i,a);
        xD.modify(i, i*a); // x * D
        if(i+1 <= N){
            D.modify(i+1,-a);
            xD.modify(i+1, -a*(i+1));
        }
    }

    while(Q--){
        cin >> type;
        if(type == 1){
            cin >> a >> b >> u;
            D.modify(a,u);
            xD.modify(a, a*u); // x * D
            if(b + 1 <= N){
                D.modify(b+1,-u);
                xD.modify(b+1, -u*(b+1));
            }
        }
        else{
            cin >> k;
            cout << (k+1) * D.query(k) - xD.query(k) - k * D.query(k-1) + xD.query(k-1) << endl;
        }
    }
}
