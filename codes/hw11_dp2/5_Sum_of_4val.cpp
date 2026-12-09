#include <chrono>
#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace std;

struct SplitMix64 {
    size_t operator()(uint64_t x) const {
        static const uint64_t fixed_random =
            chrono::steady_clock::now().time_since_epoch().count();
        x += fixed_random + 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long target;
    cin >> n >> target;

    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    unordered_map<long long, pair<int, int>, SplitMix64> seen;
    seen.max_load_factor(0.5f);
    seen.reserve(static_cast<size_t>(n) * n / 2 + 16);

    for (int j = 0; j < n; j++) {
        for (int k = j + 1; k < n; k++) {
            auto it = seen.find(target - a[j] - a[k]);
            if (it != seen.end()) {
                auto [p, q] = it->second;
                cout << p + 1 << ' ' << q + 1 << ' '
                     << j + 1 << ' ' << k + 1 << '\n';
                return 0;
            }
        }
        for (int i = 0; i < j; i++) {
            seen.emplace(a[i] + a[j], make_pair(i, j));
        }
    }

    cout << "IMPOSSIBLE\n";
}
