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
    vector<vector<int>> adj(n + 1);
    vector<int> indeg(n + 1);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        adj[a].push_back(b);
        indeg[b]++;
    }

    vector<int> answer;
    queue<int> q;

    for (int i = 1; i <= n; i++) {
        if (indeg[i] == 0) {
            q.push(i);
        }
    }

    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        answer.push_back(cur);

        for (auto nbr : adj[cur]) {
            indeg[nbr]--;
            if (indeg[nbr] == 0) {
                q.push(nbr);
            }
        }
    }

    if ((int)answer.size() == n) {
        for (auto ans : answer) {
            cout << ans << ' ';
        }
        cout << '\n';
    } else {
        cout << "IMPOSSIBLE\n";
    }

    return 0;
}
