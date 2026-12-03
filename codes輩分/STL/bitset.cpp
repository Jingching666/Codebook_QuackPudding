#include <bitset>
#include <iostream>
#include <vector>
#include <array>
using namespace std;
int main() {
    const int n = 4;
    for (int i = 0; i < (1 << n); ++i) {
        cout << bitset<n>(i) << endl;
    }
    return 0;
}
constexpr long long MAXN = 50001;
vector<int> G[MAXN];
bitset<MAXN> visited;
array<bitset<MAXN>, MAXN> table; // vector <..> A(N , M)
// array <N, M> A
void dfs(int x) {
    if (visited[x]) return;
    table[x].reset();
    table[x][x] = 1;
    for (auto y : G[x]) {
        dfs(y);
        table[x] |= table[y];
    }
}
