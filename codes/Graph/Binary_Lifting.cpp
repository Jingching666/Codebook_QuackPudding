#include <vector>

using namespace std;
using ll = long long;

struct BinaryLifting {
    int n;
    int lg;
    vector<vector<int>> t;

    // nxt[v]: where v goes in one step. Handles k < 2^lg
    BinaryLifting(const vector<int>& nxt, int lg = 32) : n((int)nxt.size()), lg(lg), t(lg, vector<int>(n)) {
        t[0] = nxt;

        for (int j = 1; j < lg; j++) {
            for (int i = 0; i < n; i++) {
                t[j][i] = t[j - 1][t[j - 1][i]];
            }
        }
    }

    int jump(int x, ll k) {
        for (int j = 0; j < lg; j++) {
            if ((k >> j) & 1) {
                x = t[j][x];
            }
        }
        return x;
    }
};
