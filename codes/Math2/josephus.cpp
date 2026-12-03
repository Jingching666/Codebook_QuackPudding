// n 個人，每 k 個人就刪除的約瑟夫遊戲
int josephus(int n, int k) {
    if (n == 1)
        return 0;
    if (k == 1)
        return n-1;
    if (k > n) // 退化成O(n)
        return (josephus(n-1, k) + k) % n;
    int cnt = n / k;
    int res = josephus(n - cnt, k); // O(klogn)
    res -= n % k; // 剩下的
    if (res < 0)
        res += n;
    else
        res += res / (k - 1); // 偏移
    return res;
}
