vector<vector<int>> anc2;
void buildAnc2(int n) {
    int logN = log2(n) + 1;
    anc2.assign(n + 1, vector<int>(logN + 1, 0));
    anc2[0][0] = 0;
    for (int u = 1; u <= n; ++u)
        anc2[u][0] = parent[u];
    for (int k = 0; k < logN; ++k)
        for (int u = 1; u <= n; ++u)
            anc2[u][k + 1] = anc2[anc2[u][k]][k];
}
int ithAnc(int x, int ith) {
  for (size_t k = 0; k < anc2[x].size(); ++k) {
    if (ith & (1 << k))
      x = anc2[x][k];
}
  return x;
}
int LCA(int a, int b) {
    if (depth[a] > depth[b])
        swap(a, b);

    // a,b same height
    b = kthAncestor(b, depth[b] - depth[a]);

    if (a == b) return a;

    // big -> small
    for (int k = (int)anc[0].size() - 1; k >= 0; k--) {
        if (anc[a][k] != anc[b][k]) {
            a = anc[a][k];
            b = anc[b][k];
        }
    }

    return parent[a]; // anc2[a][0];
