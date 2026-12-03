#include<iostream>
#include<vector>
using namespace std;
const long long mod = 1e9 + 7;
long long n,ans;
// n 计―程そ计(珼2计)
vector<int> a;
vector<int> cnt(1234567);
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin >> n;
    a.resize(n);
    int M = 0;
    for(int i=0;i<n;i++){
        cin >> a[i];
        cnt[a[i]]++;
        if(M < a[i]) M = a[i];
    }
    ans = 1;
    for(int i=M;i>=2;i--){
        int f = 0;
        for(int j = 1; j*i<=M;j++){
            f += cnt[j*i];
            if(f >= 2){
                cout << i << endl;
                return 0;
            }
        }
    }
    cout << ans << endl;
}
