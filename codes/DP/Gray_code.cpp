#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

int n;
long long dp[3][100009];
int g[3][100009];

int inverseGray(int g) {
    int n = 0;
    for (; g; g >>= 1) n ^= g;
    return n;
}

int main(){
    cin >> n; // n bit gray code

    for (long long i = 0; i < (1LL << n); ++i) {
        long long gray = i ^ (i >> 1); // 第i項
        // 轉二進位輸出
        for (int j = n - 1; j >= 0; --j) {
            cout << ((gray >> j) & 1);
        }
        cout << '\n';
    }
}
