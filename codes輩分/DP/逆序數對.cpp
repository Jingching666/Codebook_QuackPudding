vector<int> v(n);
for(int i = 0; i < n; ++i) cin >> v[i];
BIT bit; /* 如果數值範圍太大要記得做離散化 */
bit.init(*max_element(v.begin(), v.end()));
int ans = 0;
for(int i = 0; i < n; ++i) {
    ans += i - bit.query(v[i]);
    bit.modify(v[i], 1);
}
cout << ans << '\n';
