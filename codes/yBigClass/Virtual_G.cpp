// all subarray's median kth small
#include<iostream>
#include<vector>
#include<map>
#include<set>
#include<deque>
#define int long long
using namespace std;
long long n,k;
long long prefix[200005];
int bit[200005];
vector<int> a;

int lowbit(int x){
    return x & -x;
}

void modify(int x){
    for(;x<=2*n+1;x += lowbit(x)) bit[x] += 1;
}
int query(int x) { // 1 ~ x
    int sum = 0;
    for(;x;x-= lowbit(x)) sum+=bit[x];
    return sum;
}
bool check(long long x){

    prefix[0] = 0;

    for(int i=0;i<=2*n+1;i++) bit[i] = 0;
    long long ans = 0;
    modify(n+1); // prefix[0] = 0
    for(int i=1;i<=n;i++){
        if(a[i] <= x) { // <= x : 1
            prefix[i] = prefix[i-1] + 1;
        } // > x : -1
        else prefix[i] = prefix[i-1] - 1;
        modify(prefix[i]+n+1);
        long long tmp = query(prefix[i]+n); // How many median <= x
        ans += tmp;
    }

    return ans >= k;
}

signed main(){
    cin >> n >> k;
    a.resize(n+1);
    for(int i=1;i<=n;i++){
        cin >> a[i];
    }

    long long l = 0, r = 1e9;
    while(l + 1 < r){
        long long mid = l + (r-l)/2;
        if(check(mid)) r = mid;
        else l = mid;
    }
    cout << r << "\n";
}
