#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <queue>

using namespace std;
using ll = long long;

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> color(n + 1);
    auto bfs = [&](int src) -> void {
        queue<int> q;
        q.emplace(src);
        color[src] = 1;

        while (!q.empty()) {
            auto cur = q.front();
            q.pop();

            for (auto nbr : adj[cur]) {
                if (!color[nbr]) {
                    q.emplace(nbr);
                    color[nbr] = 3 - color[cur];
                } else {
                    if (color[nbr] == color[cur]) {
                        cout << "IMPOSSIBLE\n";
                        exit(0);
                    }
                }
            }
        }
    };

    for (int i = 1; i <= n; i++) {
        if (!color[i]) {
            bfs(i);
        }
    }

    for (int i = 1; i <= n; i++) {
        cout << color[i] << ' ';
    }
    cout << '\n';

    return 0;
}
