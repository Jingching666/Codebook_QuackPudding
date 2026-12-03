#include <fstream>  // 引入檔案串流標頭檔
std::ofstream fout("output.txt");

//algorithm
#include <algorithm>
#include <functional>
swap(v1,v2) / v1.swap(v2)	//交換兩 vector

find(v.begin(), v.end(), val)	//在 v 中查找 val，找到返回指定元素的迭代器，找不到返回结束迭代器 end()
count(v.begin(), v.end(), val)	//計算 v 中 val 出現的次數

replace(v.begin(), v.end(), val, new_val)	//將 v 中的 val 全部替換成 new_val

sort(v.begin(), v.end())	//排序 v 升序
sort(v.begin(), v.end(), greater<int>)
bool mycompare(int a, int b) {
    return a > b; // 降序排列
}
sort(v.begin(), v.end(), mycmp)
sort(v.rbegin(), v.rend())

reverse(v.begin(), v.end())	//反轉 v

merge(v1.begin(), v1.end(), v2.begin(), v2.end(), v3.begin())	//將 v1 與 v2 合併到 v3

binary_search(v.begin(), v.end(), val)	//二分搜，如果在 v 中有找到 val 回傳 1，否則回傳 0

lower_bound(v.begin(), v.end(), val)	//回傳在 v.begin() 位置(包含)到 v.end() 位置(不含)之間第一個 >= val 的元素的位置
upper_bound(v.begin(), v.end(), val)	//回傳在 v.begin() 位置(包含)到 v.end() 位置(不含)之間第一個 > val 的元素的位置
//return v.end() 代表沒有
next_permutation(v.begin(),v.end())	//下一个排列组合
prev_permutation(v.begin(),v.end())	//上一个排列组合

vector<int> V(5);
fill(V.begin(), V.end(), 7122); //7122 7122 7122 7122 7122

//vector
#include <vector>

vector<int> v(size, val);
vector<int> v({val, val, val});
vector<int> v2(v1);
vector<int> v2(v1.begin()+1, v1.end()-2);

v.clear(); //O(n)
v.empty()
v.size()
v.resize(size, val); //多出的加val O(n)
v.insert(it, val); //O(n)
v.erase(it); //O(n)
v.front() / v.back() //return int
v.push_back(val); / v.emplace_back(val); //均O(1)
v.pop_back(); //O(1)
v.assign(5, -1);    //-1 -1 -1 -1 -1
v.assign({1, 2, 3});    //1 2 3

//deque
#include <deque>

deque<int> dq;
dq.push_front(val) / dq.emplace_front(val)	//將 val 加入 dq 前端
dq.push_back(val) / dq.emplace_back(val)	//將 val 加入 dq 尾端
dq.pop_front()	//移除 dq 最前端元素
dq.pop_back()	//移除 dq 最尾端元素
//複雜度皆為 O(1)

struct cmp {
    bool operator()(int a, int b) {
        return a < b; //大->小
    }
};

//priority_queue
#include <queue>

priority_queue<int> pq; //大->小 max heap
priority_queue<int, vector<int>, greater<int> > pq;  //小->大
priority_queue<int, vector<int>, cmp> pq;
pq.size(),pq.empty()	//同 vector，複雜度O(1)
pq.top()	//回傳 pq 中最大或最小的元素，複雜度O(1)
pq.push(val) / pq.emplace(val)	//將 val 加入 pq 中，複雜度O(logn)
pq.pop()	//將 pq 中最大或最小的元素移除，複雜度O(logn)

//set
#include <set>
set<int> s{1, 2, 3, 4, 5};
set<int, cmp> s;
s.size() / s.empty()	//同 vector
s.insert(K)	//在 s 中放入一個鍵值為 k 的元素，若本來就有，則什麼事都不會做 O(logn)
s.erase(K)	//刪除鍵值為 k 的元素，並回傳刪除的個數 O(logn)
//return 刪除了幾個元素
s.erase(it first,it last)	//刪除 [first,last)，若沒有指定 last 則只刪除 first，複雜度與刪除的個數呈線性
s.find(K)	//回傳指向鍵值為 k 的迭代器，若 k 值不存在，則回傳 s.end() O(logn)
s.count(K)	//回傳有幾個鍵值為 k 的元素 O(logn)
s.lower_bound(K)	//回傳迭代器指向第一個鍵值大於等於 k 的項 O(logn)
s.upper_bound(K)	//回傳迭代器指向第一個鍵值大於 k 的項 O(logn)

multiset<int> ms;
ms.erase(val); //會刪除所有值為 val 的元素。
ms.erase(st.find(val)); //只刪除第一個值為 val 的元素。

// Union By Rank
void Union(int a, int b) {
    int pa = find_root(a), pb = find_root(b);
    if (rank[pa] > rank[pb])
    swap(pa, pb);
    parent[pa] = pb;
    if (rank[pa] == rank[pb])
    ++rank[pb];
}
