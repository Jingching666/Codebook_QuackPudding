// Maximum GCD Pair
// 從 n 個正整數中選兩個數，使 gcd 最大
// Time: O(n + M log M), Space: O(M)
// n >= 2, M = max(a[i])

int maxGCD(const vector<int> &a){
    int M = *max_element(a.begin(), a.end());
    vector<int> cnt(M+1);

    for(int x : a) cnt[x]++;

    for(int i=M;i>=1;i--){
        int f = 0;
        for(int j=i;j<=M;j+=i){
            f += cnt[j];
            if(f >= 2) return i;
        }
    }
    return 1;
}