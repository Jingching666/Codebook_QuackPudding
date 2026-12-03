int n;
int Arr[MAXN];
int Sparse[MAXN_LOG][MAXN];
void init() {
    for (int i = 0; i < n; ++i) Sparse[0][i] = Arr[i];
    for (int k = 1; (1 << k) <= n; ++k)
    for (int i = 0; i + (1 << k) <= n; ++i)
    Sparse[k][i] = min(Sparse[k - 1][i], Sparse[k - 1][i + (1 << (k - 1))]);
}
int query(int l, int r) {
    int k = std::__lg(r - l + 1); // O(1) ºâ log ªº¶ÂÅ]ªk
    return min(Sparse[k][l], Sparse[k][r - (1 << k) + 1]);
}
