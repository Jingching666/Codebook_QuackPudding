#include <iostream>
#include <vector>
using namespace std;
using ll = long long;

// 計算 gcd(a[i], a[j]) = k 的數對數量 (i < j)
// a[i] 必須是正整數
// M = max(a[i])
// Time: O(n + M log M), Space: O(M)

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int n, M = 0;
    cin >> n;

    vector<int> a(n);
    for(int i=0;i<n;i++){
        cin >> a[i];
        M = max(M, a[i]);
    }

    vector<int> cnt(M+1);
    vector<ll> all(M+1), t(M+1);

    for(int x : a) cnt[x]++;

    // all[i]: 能被 i 整除的數字個數
    for(int i=1;i<=M;i++){
        for(int j=i;j<=M;j+=i){
            all[i] += cnt[j];
        }
    }

    // t[i]: gcd 恰好等於 i 的數對數量
    for(int i=M;i>=1;i--){
        t[i] = all[i] * (all[i]-1) / 2;

        // 扣除 gcd 為 i 的其他倍數的數對
        for(int j=2*i;j<=M;j+=i){
            t[i] -= t[j];
        }
    }

    cout << t[1]; // 互質數對的數量
}