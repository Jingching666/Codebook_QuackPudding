string getLongestPalindromicSubstring(const string &s) {
  string t = "#";
  for (char c : s) t += c, t += "#"; // 構建 #a#b#c#

  int n = t.size();
  string rev = t, concat = t + "$" + (reverse(rev.begin(), rev.end()), rev);

  auto [SA, Rank] = buildSuffixArray(concat);
  SparseTable st;
  st.build(buildHeight(concat, SA, Rank));

  int maxLen = 0, center = 0;
  for (int i = 0; i < n; i++) {
    // 透過 LCP 獲取以 i 為中心的回文半徑
    int lcp = st.query(Rank[i], Rank[n + 1 + (n - 1 - i)]);
    if (lcp - 1 > maxLen) {
      maxLen = lcp - 1;
      center = i;
    }
  }

  // 直接從原字串 s 擷取：中心 i 對應原索引為 (i-1)/2
  return s.substr((center - maxLen) / 2, maxLen);
}
