#include<iostream>
#include<vector>
#define ll long long
using namespace std;
const ll mod = 1e9 + 7;
ll n, ans,t;
ll fast_pow(ll a,ll p,ll mod){
    ll ret = 1;
    while(p){
        if(p & 1) ret = (ret*a)%mod;
        p >>= 1;
        a = (a*a)%mod;
    }
    return ret;
}
pair<ll,ll> extgcd(ll a, ll b){
    if(b == 0) return{1,0};
    auto [xp, yp] = extgcd(b, a%b);
    return {yp, xp - a/b * yp};
}
ll inv(ll val, ll m){ // 模反元素
    return extgcd(val,m).first;
}
vector<ll> garner(const vector<ll> &r, const vector<ll> &M){
    vector<ll> X(r.size());
    vector<ll> coe(M.size(),1);
    vector<ll> consts(M.size(),0);
    for(ll k=0; k < r.size();k++){
        X[k] = (r[k] - consts[k]) * inv(coe[k], M[k]) % M[k];
        if(X[k] < 0) X[k] += M[k];
        for(ll i = k+1; i<M.size();i++){
            consts[i] = (consts[i] + X[k]*coe[i])% M[i];
            coe[i] = coe[i] * M[k] % M[i];
        }
    }
    return X;
}
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin >> n;
    while(n--){
        vector<ll> M;
        vector<ll> r;
        for(int i=0;i<3;i++){
            cin >> t;
            M.push_back(t);
            cin >> t;
            r.push_back(t);
        }
        /*
        X = r0 (mod m0)
        X = r1 (mod m1)
        X = r2 (mod m2)
        */
        ll m = M[0] * M[1] * M[2];
        ll m1 = m / M[0];
        ll m2 = m / M[1];
        ll m3 = m / M[2];
        ll t1 = inv(m1,M[0]);
        ll t2 = inv(m2,M[1]);
        ll t3 = inv(m3,M[2]);
        ans = (__int128)((r[0]*m1*t1 + r[1]*m2*t2 + r[2]*m3*t3)%m+m)%m;

        //vector<ll> x = garner(r,M); 上方用 CRT, this-> garner
        //ans = x[0] + x[1] * M[0] + x[2] * M[0] * M[1];
        cout << ans << endl;
    }
}
