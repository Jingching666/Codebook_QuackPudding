#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <queue>
#include <tuple>

using namespace std;
using ll = long long;

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vector<tuple<int, int, int>> edges;

    for (int i = 0; i < m; i++) {
        int a, b, x;
        cin >> a >> b >> x;
        edges.emplace_back(a, b, -x);
    }

    vector<ll> dist(n + 1, 4e18);
    dist[1] = 0;
    for (int i = 0; i < 2 * n; i++) {
        for (auto [u, v, w] : edges) {
            if (dist[u] != 4e18 && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (i >= n) {
                    dist[v] = -4e18;
                }
            }
        }
    }

    if (dist[n] == -4e18) {
        cout << -1 << '\n';
    } else {
        cout << -dist[n] << '\n';
    }

    return 0;
}
