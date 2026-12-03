#include<iostream>
#include<vector>
#include<set>
#include<map>
#include<algorithm>

using namespace std;
// two pointers
int n,target;
vector<pair<int,int>> a;

int main(){
    cin >> n >> target;
    a.resize(n+1);
    for(int i=1;i<=n;i++) {
        cin >> a[i].first;
        a[i].second = i;
    }
    sort(a.begin(),a.end());

    int l=1,r=n;
    long long sum = 0;

    for(l = 1; l + 3 <= n; l++){
        for(r=n; r - l >= 3 ; r--){
            sum = a[l].first + a[r].first;
            int L = l+1, R = r-1;
            while(L != R){
                long long t = sum + a[L].first + a[R].first;
                if(t == target){
                    cout << a[l].second << " " << a[L].second << " " << a[R].second << " " << a[r].second << "\n";
                    return 0;
                }
                if(t > target) R--;
                else L++;
            }
        }
    }
    cout << "IMPOSSIBLE\n";
}
