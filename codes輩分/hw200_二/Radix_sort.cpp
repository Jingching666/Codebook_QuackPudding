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
void bucket_sort(vector<unsigned> &Arr) {
    vector<unsigned> Bucket(10, 0), Tmp(Arr.size());
    unsigned base = 1;
    for (unsigned T = 1; T <= 10; ++T) {
      counting_sort(Arr, Tmp, Bucket,
      [base](unsigned x) { return (x / base) % 10; });
      Arr.swap(Tmp);
      base *= 10;
    }
}
