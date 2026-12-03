#include<iostream>
#include<vector>

using namespace std;
const long long mod = 1e9 + 7;
long long n, ans;
long long fast_pow(long long a,long long p, long long mod){
    long long ret = 1;
    while(p){
        if(p & 1) ret = (ret*a)%mod;
        p >>= 1;
        a = (a*a)%mod;
    }
    return ret;
}
int main(){
    cin >> n;
    long long i = 1;
    long long inv_2 = fast_pow(2, mod-2,mod);
    //cout << "inv 2 = " << inv_2 << endl;
    while(i <= n){
        long long q = n / i;
        long long to = n / q; // 10 5 3 2 2 1 1 1 1 1
        ans = (ans + (__int128)q*(to - i + 1)%mod * (to + i)%mod*inv_2)%mod;
        i = to + 1;
    }
    cout << ans;
}
