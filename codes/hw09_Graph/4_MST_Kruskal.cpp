#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <queue>
#include <tuple>

using namespace std;
using ll = long long;

struct DSU{
    vector<int> parent;
    vector<int> sizes;
    DSU(int n) : parent(n), sizes(n, 1) {
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;

        if (sizes[x] < sizes[y]) swap(x, y);
        parent[y] = x;
        sizes[x] += sizes[y];
        return true;
    }
};

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vector<tuple<int, int, int>> edges;

    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        edges.emplace_back(c, a, b);
    }
    sort(edges.begin(), edges.end());

    DSU dsu(n + 1);
    int cnt = 0;
    ll answer = 0;

    for (auto [w, x, y] : edges) {
        if (dsu.unite(x, y)) {
            cnt++;
            answer += w;
        }
    }

    if (cnt == n - 1) {
        cout << answer << '\n';
    } else {
        cout << "IMPOSSIBLE\n";
    }

    return 0;
}
