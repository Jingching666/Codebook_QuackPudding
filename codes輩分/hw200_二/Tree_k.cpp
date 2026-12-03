// 整棵樹不超過k的path Num

vector<int> size;
// 樹重心
pair<int, int> tree_centroid(int u, int parent, const int sz) {
    size[u] = 1;
    pair<int, int> ans(INT_MAX, -1);
    int max_size = 0;
    for (auto [v, cost] : Tree[u]) {
      if (v == parent || visit[v])
        continue;
      ans = min(ans, tree_centroid(v, u, sz));
      size[u] += size[v];
      max_size = max(max_size, size[v]);
    }
    max_size = max(max_size, sz - size[u]);
    return min(ans, make_pair(max_size, u));
}


int centroid_decomposition(int u, int sz) {
    int center = tree_centroid(u, -1, sz).second;
    int ans = cal(center, 0);
    visit[center] = true;
    for (auto [v, cost] : Tree[center]) {
      if (visit[v])
        continue;
      ans -= cal(v, cost);
      ans += centroid_decomposition(v, size[v]);
    }
    return ans;
}
