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
    vector<vector<pair<int, int>>> adj(n + 1);

    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].emplace_back(b, c);
    }

    vector<ll> dist(n + 1, 4e18);
    using P = pair<ll, int>;
    priority_queue<P, vector<P>, greater<>> pq;
    pq.emplace(0, 1);
    dist[1] = 0;

    while (!pq.empty()) {
        auto [d, cur] = pq.top();
        pq.pop();
        if (dist[cur] < d) continue;

        for (auto [nbr, w] : adj[cur]) {
            if (d + w < dist[nbr]) {
                pq.emplace(d + w, nbr);
                dist[nbr] = d + w;
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        cout << dist[i] << ' ';
    }
    cout << '\n';

    return 0;
}
