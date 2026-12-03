#include<iostream>
#include<vector>
#include<functional>
using namespace std;
// 1 ~ b，多少和a互質
vector<int> factorization(int n) {
    vector<int> ans;
    for (long long i = 2; i * i <= n; i++) {
    if (n % i == 0) {
        while (n % i == 0) n /= i;
        ans.emplace_back(i);
        }
    }
    if (n != 1) ans.emplace_back(n);
    return ans;
}

void inclusion_exclusion_principle(const vector<int> &prime_factor, function<void(int, int)> callback) {
    long long ans = 0;
    unsigned S = (1u << prime_factor.size()) - 1;
    for (unsigned subset = 1; subset <= S; ++subset) {
        int flag = -1, product = 1;
        for (size_t i = 0; i < prime_factor.size(); ++i) {
            if ((subset >> i) & 1) {
                flag *= -1;
                product *= prime_factor[i];
            }
        }
        callback(flag, product);
    }
}

int main(){
    int a, b;
    cin >> a >> b;
    long long ans = 0; // 要注意計算過程中 overflow
    auto prime_factor = factorization(a);
    inclusion_exclusion_principle(prime_factor, [&](int flag, int product) {
    ans += flag * (b / product);
    });
    cout << b - ans << endl;
}
