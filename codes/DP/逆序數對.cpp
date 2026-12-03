vector<int> v(n);
for(int i = 0; i < n; ++i) cin >> v[i];
BIT bit;
bit.init(*max_element(v.begin(), v.end()));
int ans = 0;
for(int i = 0; i < n; ++i) {
    ans += i - bit.query(v[i]);
    bit.modify(v[i], 1);
}
cout << ans << '\n';
