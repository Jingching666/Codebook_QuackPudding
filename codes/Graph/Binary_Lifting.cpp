#include <iostream>
#include <vector>

using namespace std;
using ll = long long;

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;

    vector<vector<int>> t(32, vector<int>(n + 1));
    for (int i = 1; i <= n; i++) {
        cin >> t[0][i];
    }

    for (int j = 1; j < 32; j++) {
        for (int i = 1; i <= n; i++) {
            t[j][i] = t[j - 1][t[j - 1][i]];
        }
    }

    for (int i = 0; i < q; i++) {
        int x, k;
        cin >> x >> k;

        for (int j = 0; j < 32; j++) {
            if ((k >> j) & 1) {
                x = t[j][x];
            }
        }
        cout << x << '\n';
    }

    return 0;
}
