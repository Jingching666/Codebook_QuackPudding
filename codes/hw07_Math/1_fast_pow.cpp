#include<iostream>
using namespace std;
const long long mod = 1e9 + 7;
long long n,a,b,c;
// a^b^c % mod
long long fast_pow(long long a,long long b, long long mod){
    long long ans = 1;
    while(b){
        if(b & 1) ans = (a * ans)%mod;
        b >>= 1;
        a = (a*a)%mod;
    }
    return ans;
}
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin >> n;
    while(n--){
        cin >> a >> b >> c;
        cout << fast_pow(a, fast_pow(b,c,mod - 1),mod) << endl;
    }
}
