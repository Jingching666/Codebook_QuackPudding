#include<iostream>
#include<vector>
// n 计いΤ碭癸が借
using namespace std;
const long long mod = 1e9 + 7;
long long n,ans;

vector<int> a;
vector<int> cnt(1234567);
vector<long long> all(1234567);
vector<long long> t(1234567);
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
    for(int i=1;i<=M;i++){
        for(int j=1;j*i <= M ; j++){
            all[i] += cnt[i*j]; // Τ计 i 计
        }
    }
    for(int i=M;i>=1;i--){
        t[i] = all[i] * (all[i] - 1) / 2; // 程そ计 i 舱
        for(int j=2;j*i <= M ; j++){
            t[i] -= t[j*i];
        }
    }
    cout << t[1];
}
