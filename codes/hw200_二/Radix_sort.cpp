template <class Ty, class BucketTy, class FuncTy>
void counting_sort(const Ty &Input, Ty &Output, BucketTy &Bucket,
FuncTy getKey) {
    fill(Bucket.begin(), Bucket.end(), 0);
    for (auto x : Input)
      ++Bucket[getKey(x)];
    partial_sum(Bucket.begin(), Bucket.end(), Bucket.begin());
    for (auto Iter = Input.rbegin(); Iter != Input.rend(); ++Iter)
      Output[--Bucket[getKey(*Iter)]] = move(*Iter);
}
// 使用方法：
vector<int> a = {3, 1, 4, 1, 2};
vector<int> b(a.size());
vector<int> bucket(5);

counting_sort(a, b, bucket, [](int x){
    return x;
});
// b = {1, 1, 2, 3, 4}

// == Radix Sort：非負整數排序 ==
// Time: O(D*n), Space: O(n)
// D 為十進位位數

void radix_sort(vector<unsigned> &a){
    if(a.empty()) return;

    unsigned M = *max_element(a.begin(), a.end());
    vector<unsigned> tmp(a.size());

    for(long long base=1;base<=M;base*=10){
        int cnt[10] = {};

        for(unsigned x : a)
            cnt[(x/base)%10]++;

        for(int i=1;i<10;i++)
            cnt[i] += cnt[i-1];

        for(int i=(int)a.size()-1;i>=0;i--){
            int key = (a[i]/base)%10;
            tmp[--cnt[key]] = a[i];
        }

        a.swap(tmp);
    }
}