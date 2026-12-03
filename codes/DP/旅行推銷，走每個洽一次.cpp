const int MAXN = 15;
int n; // 點的編號為 0 ~ n-1
int dist[MAXN][MAXN];
int DP[MAXN][1u << MAXN];
void dfs(int x);
int solve() {
    return dfs(0, (1u << n) - 1);
}

int dfs(int x, unsigned used) {
    if (used == 0) {
    if (x == 0) return 0;
        return 0x3f3f3f3f;
    }
    if (DP[x][used]) return DP[x][used];
    int ans = 0x3f3f3f3f;
    for (int y = 0; y < n; ++y) {
    if (y == x || (used & (1u << y)) == 0)
        continue;
        used ^= (1u << y);
        ans = min(ans, dfs(y, used) + dist[y][x]);
        used ^= (1u << y);
    }
    return DP[x][used] = ans;
}

// By loop
int solve() {
    for (unsigned U = 0; U < (1u << n); ++U) {
        for (int x = 0; x < n; ++x) {
        if (U == 0) {
            if (x == 0) DP[x][U] = 0;
            else DP[x][U] = 0x3f3f3f3f;
            continue;
        }
        int ans = 0x3f3f3f3f;
        for (int y = 0; y < n; ++y) {
            if (y == x || (U & (1u << y)) == 0)
                continue;
        U ^= (1u << y);
        ans = min(ans, DP[y][U] + dist[y][x]);
            U ^= (1u << y);
        }
            DP[x][U] = ans;
        }
    }
    return DP[0][(1u << n) - 1];
}
