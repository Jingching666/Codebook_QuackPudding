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
// ¼Ò¤Ï¤¸¯À
pair<ll,ll> extgcd(ll a, ll b){
    if(b == 0) return{1,0};
    auto [xp, yp] = extgcd(b, a%b);
    return {yp, xp - a/b * yp};
}
ll inv(ll val, ll m){
    return extgcd(val,m).first;
}

ll wow[1000009];
ll wow_inv[1000009];
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin >> n;

    wow[0] = 1;
    for(int i=1;i<=1e6;i++){
        wow[i] = (wow[i-1] * i)%mod;
    }
    wow_inv[0] = 1;
    wow_inv[1000000] = fast_pow(wow[1000000],mod-2,mod);
    for(int i=1e6 - 1; i>=1;i--){
        wow_inv[i] = (wow_inv[i+1] * (i+1))%mod;
    }
    //cout << "3 : "<< wow_inv[2] << endl;
    while(n--){
        ll a,b;
        cin >> a >> b; // C a¨úb
        ll ppp = ((wow[a] * wow_inv[b]%mod * wow_inv[a-b]%mod)%mod+mod)%mod;
        cout << ppp << endl;
    }
}
