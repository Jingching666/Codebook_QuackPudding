#include<iostream>
#include<vector>
#include<algorithm>

// for partial Sum (array -> prefix)
#include<numeric>
using namespace std;
bool iss_prime(int n) {
    if (n <= 1) return false;
    for (long long i = 2; i * i <= n; ++i)
        if (n % i == 0)
            return false;
    return true;
}

// 歐拉線性篩法，最快
vector<int> primes;
vector<bool> is_prime;
void sieve(int n) {
    primes.clear();
    is_prime.assign(n + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i < n; ++i) {
        if (is_prime[i]) primes.emplace_back(i);
        for (auto p : primes) {
            if (1LL * i * p > n) break;
            is_prime[i * p] = false;
            if (i % p == 0) break;
        }
    }
}
vector<int> prefix_sum;

int main(){
    int n =1e7;
    sieve(n);
    prefix_sum.resize(n+1);
    prefix_sum.assign(is_prime.begin(), is_prime.end());
    partial_sum(prefix_sum.begin(), prefix_sum.end(), prefix_sum.begin());
    int a = 3, b = 7;
    cout << prefix_sum[b] - prefix_sum[a-1];} // 區間質數
