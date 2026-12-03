#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

long long lowbit(int x){
    return x & -x;
}
struct BIT{
    vector<long long> bit;
    int n;
    void init(int _n){
        n = _n;
        bit.resize(n+1);
    }
    long long query(int x){
        long long ret = 0;
        for(; x; x-=lowbit(x))
            ret = max(ret, bit[x]);
        return ret;
    }
    void modify(int x,long long val){
        for(;x <= n; x += lowbit(x))
            bit[x] = max(bit[x],val);
    }
};

vector<long long> a,h;
long long ans;
int N;

int main(){
    cin >> N;
    a.resize(N+1);
    h.resize(N+1);
    BIT b;
    b.init(N);

    for(int i=1;i<=N;i++) cin >> h[i];
    for(int i=1;i<=N;i++) cin >> a[i];
    for(int i=1;i<=N;i++){
        long long best = b.query(h[i] - 1);
        if(best + a[i] > ans) {
            ans = best + a[i];
        }
        b.modify(h[i], best + a[i]);
    }
    cout << ans ;
}
