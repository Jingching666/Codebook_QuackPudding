// Cartesian Tree 笛卡兒樹 (Min Heap)
// Time: O(n), Space: O(n)
// 1-indexed, 0 表示不存在的節點
// 中序走訪順序與原始陣列順序相同
// a[parent] <= a[child]

struct CartesianTree{
    vector<int> lc, rc, parent;
    int root;

    // a[1] ~ a[n]
    void build(const vector<int> &a){
        int n = a.size()-1;

        lc.assign(n+1,0);
        rc.assign(n+1,0);
        parent.assign(n+1,0);

        vector<int> st; // 單調遞增 stack
        root = 0;

        for(int i=1;i<=n;i++){
            int last = 0;

            // 將比 a[i] 大的節點 pop 掉
            while(!st.empty() && a[st.back()] > a[i]){
                last = st.back();
                st.pop_back();
            }

            // 最後被 pop 的節點成為 i 的左子樹
            if(last){
                lc[i] = last;
                parent[last] = i;
            }

            // i 成為目前 stack top 的右子樹
            if(!st.empty()){
                rc[st.back()] = i;
                parent[i] = st.back();
            }
            else{
                root = i;
            }

            st.push_back(i);
        }
    }
};