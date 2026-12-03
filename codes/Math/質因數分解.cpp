#include<iostream>
#include<vector>
using namespace std;

int n = 100000;
vector<int> primes;
vector<int> LPFs(n + 1, 1); // Least Prime Factor

void print_prime_factor(int x) {
    while (x != 1) {
    int factor = LPFs[x], cnt = 0;
    for (; x % factor == 0; ++cnt)
        x /= factor;
        cout << factor << ": " << cnt << endl;
    }
}
int main(){
    n = 100000;
    for (int i = 2; i < n; ++i) {
        if (LPFs[i] == 1) {
            LPFs[i] = i;
            primes.emplace_back(i);
        }
        for (auto p : primes) {
            if (1LL * i * p > n) break;
            LPFs[i * p] = p;
            if (i % p == 0) break;
        }
    }
    print_prime_factor(9999);
}
