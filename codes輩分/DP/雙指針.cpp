CSES 1141 - Playlist 回家思考題
• 給你一個數字序列 𝑆 = 𝑠1, 𝑠2, … , 𝑠𝑛
• 請你找出一個最長的子序列 𝑆 𝐿, 𝑅
使得 𝑠𝐿
, 𝑠𝐿+1, … , 𝑠𝑅 皆為不同數字
• 如何套用 Two Pointer?
• 𝐿, 𝑅 夾的區間需要維護什麼性質 ?
• 動 𝐿, 𝑅 的規則 ?

int ans = -1;
map<int, int> cnt;
for (int L = 0, R = 0; R < n; ++R) {
    ++cnt[S[R]];
    while (cnt[S[R]] != 1) { // 被數過了
        --cnt[S[L++]]; // 扣到沒被數過
    }
    ans = max(ans, R - L + 1);
}
