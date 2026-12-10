// ===== KMP Algorithm =====
// Build: O(m), Matching: O(n+m)
// Space: O(m)，不含答案陣列
// 0-indexed

// Pi[i]: S[0~i] 最長相同 proper prefix/suffix 的最後一個 index
// Pi[i]+1 才是相同 prefix/suffix 的長度
// Pi[i]=-1 表示沒有相同的非空 prefix/suffix
vector<int> buildPi(const string &S){
    if(S.empty()) return {};

    vector<int> Pi(S.size());
    int j = -1;
    Pi[0] = -1;

    for(int i=1;i<(int)S.size();i++){

        // 字元不匹配，退回較短的 prefix
        while(j != -1 && S[i] != S[j+1])
            j = Pi[j];

        // 字元匹配，延長目前的 prefix
        if(S[i] == S[j+1]) ++j;

        Pi[i] = j;
    }
    return Pi;
}

// 找出 pattern 在 text 中所有出現的起始位置
// 允許重疊匹配，回傳 0-indexed 的位置
// pattern 不可為空字串
vector<size_t> matching_all(const string &text,
                            const string &pattern){
    if(pattern.empty()) return {};

    auto Pi = buildPi(pattern);
    vector<size_t> ans;
    int j = -1;

    for(size_t i=0;i<text.size();i++){

        // 不匹配時，利用 Pi 跳過已知不可能的位置
        while(j != -1 && pattern[j+1] != text[i])
            j = Pi[j];

        // 匹配長度增加 1
        if(pattern[j+1] == text[i]) ++j;

        // 整個 pattern 匹配成功
        if(j+1 == pattern.size()){
            ans.emplace_back(i+1-pattern.size());

            // 繼續搜尋，允許重疊匹配
            j = Pi[j];
        }
    }
    return ans;
}
// 使用方式：
string text = "abababa";
string pattern = "aba";

auto ans = matching_all(text,pattern);

// ans = {0,2,4}
cout << ans.size(); // 出現 3 次

// ===== Z Algorithm =====
// Time: O(n), Space: O(n)
// 0-indexed
// Z[i]: S[i~n-1] 與 S 的最長共同前綴長度 (LCP)
// Z[0] = 0（依此模板的定義）

vector<int> buildZ(const string &S){
    int L = 0, R = 0, n = S.size();
    vector<int> Z(n);

    // [L,R] 為目前已知最右側的匹配區間
    // S[L~R] == S[0~R-L]

    for(int i=1;i<n;i++){

        // Case 2: i 在 [L,R] 內，
        // 且對應的 Z 值完全落在區間內
        // 可以直接使用之前的答案
        if(i <= R && i+Z[i-L]-1 < R){
            Z[i] = Z[i-L];
        }
        else{
            // Case 1: i 在 [L,R] 外
            // Case 3: 匹配可能延伸到 R 以外

            // 已經確定可以匹配的長度
            Z[i] = max(0,R-i+1);

            // 繼續向右匹配，注意字串邊界
            while(i+Z[i] < n && S[Z[i]] == S[i+Z[i]])
                ++Z[i];

            // 更新匹配區間
            L = i;
            R = i+Z[i]-1;
        }
    }
    return Z;
}
// 使用方式
string S = "aabcaabxaaaz";
auto Z = buildZ(S);

// Z = {0,1,0,0,3,1,0,0,2,2,1,0}

// 使用 Z Algorithm 找出所有匹配位置
// Time: O(n+m)
// '#' 不可出現在 text 或 pattern 中
vector<int> matching_Z(const string &text,
                       const string &pattern){
    if(pattern.empty()) return {};

    string S = pattern + "#" + text;
    auto Z = buildZ(S);

    int m = pattern.size();
    vector<int> ans;

    for(int i=m+1;i<(int)S.size();i++){
        if(Z[i] == m)
            ans.push_back(i-m-1);
    }
    return ans;
}