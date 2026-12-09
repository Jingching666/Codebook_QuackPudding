#include <bits/stdc++.h>
using namespace std;

// NTT: Number Theoretic Transform
// Time: O(N log N)
// N = next power of 2 >= a.size()+b.size()-1
// MOD = 998244353, ROOT = 3
// N <= 2^23
//
// c = convolution(a,b)
// c[k] = sum(a[i]*b[j]), where i+j=k
// 所有結果皆對 MOD 取模
//
// 用途：
// 1. 多項式乘法
// 2. 統計兩數和的出現次數
// 3. 字串匹配
// 4. 大數乘法

using int64 = long long;

constexpr int MOD = 998244353;
constexpr int ROOT = 3;

int modPow(int a, int e) {
    int64 result = 1;

    while (e > 0) {
        if (e & 1) {
            result = result * a % MOD;
        }

        a = int64(a) * a % MOD;
        e >>= 1;
    }

    return (int)result;
}

void transform(vector<int>& a, bool inverse) {
    int n = (int)a.size();

    // n must be a power of two.
    assert(n > 0 && (n & (n - 1)) == 0);

    // 998244353 supports lengths up to 2^23.
    assert(n <= (1 << 23));

    // Bit-reversal permutation.
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;

        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }

        j ^= bit;

        if (i < j) {
            swap(a[i], a[j]);
        }
    }

    // Merge blocks of length 2, 4, 8, ...
    for (int len = 2; len <= n; len <<= 1) {
        int wLen = modPow(ROOT, (MOD - 1) / len);

        if (inverse) {
            wLen = modPow(wLen, MOD - 2);
        }

        for (int left = 0; left < n; left += len) {
            int64 w = 1;
            int half = len >> 1;

            for (int j = 0; j < half; ++j) {
                int u = a[left + j];

                int v = int(
                    w * a[left + j + half] % MOD
                );

                int sum = u + v;
                if (sum >= MOD) {
                    sum -= MOD;
                }

                int difference = u - v;
                if (difference < 0) {
                    difference += MOD;
                }

                a[left + j] = sum;
                a[left + j + half] = difference;

                w = w * wLen % MOD;
            }
        }
    }

    if (inverse) {
        int inverseN = modPow(n, MOD - 2);

        for (int& value : a) {
            value = int64(value) * inverseN % MOD;
        }
    }
}

vector<int> convolution(
    vector<int> a,
    vector<int> b
) {
    if (a.empty() || b.empty()) {
        return {};
    }

    int requiredSize =
        (int)a.size() + (int)b.size() - 1;

    int n = 1;

    while (n < requiredSize) {
        n <<= 1;
    }

    assert(n <= (1 << 23));

    a.resize(n);
    b.resize(n);

    transform(a, false);
    transform(b, false);

    for (int i = 0; i < n; ++i) {
        a[i] = int64(a[i]) * b[i] % MOD;
    }

    transform(a, true);

    a.resize(requiredSize);
    return a;
}

long long number_of_valid_average_scores(const int len, const int* arr[3]){
    vector<int> a,b,c;
    a.resize(5002);
    b.resize(5002);
    c.resize(len);
    for(int i=0;i<len;i++){
        a[arr[0][i]]++;
        b[arr[1][i]]++;
        c[i] = arr[2][i];
    }
    // a[i] + b[j] == 2*c[k]
    vector<long long> sum = convolution(a,b);
    long long ret = 0;
    for(int i=0;i<len;i++){
        ret += sum[2*c[i]];
    }
    return ret;
}


int main(){
    vector<int> a,b;
    int n,m;
    cin >> n >> m;
    a.resize(n);
    b.resize(m);
    for(int i=0;i<n;i++) cin >> a[i];
    for(int j=0;j<m;j++) cin >> b[j];
    vector<int> c = convolution(a, b);
    for(int i=0;i<c.size();i++) cout << c[i] << " \n"[i==c.size()-1];
}
