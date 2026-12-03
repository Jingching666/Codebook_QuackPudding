#include<iostream>
#include<algorithm>
#include<vector>

using namespace std;

int N,Q;
string S;
int grid[1002][1002];

long long lowbit(long long x) {
    return x & -x;
}
struct BIT{
    vector<long long> bit;
    int n;
    void init(int _n){
        n = _n;
        bit.resize(n+1);
    }
    void modify(int x,int add){
        for(;x <= n ;x += lowbit(x))
            bit[x] += add;
    }
    long long query(int x) const {
        long long sum = 0;
        for(;x;x-=lowbit(x))
            sum += bit[x];
        return sum;
    }
};

struct BIT2D{
    vector<BIT> bit2;
    int m;
    void init(int _m,int _n){
        m = _m;
        bit2.resize(m+1);
        for(auto &b : bit2) b.init(_n);
    }
    void modify(int x,int y,int add){
        for(; x <= m; x+= lowbit(x))
            bit2[x].modify(y,add);
    }
    long long query(int x,int y) const{
        long long sum = 0;
        for(; x; x -= lowbit(x))
            sum += bit2[x].query(y);
        return sum;
    }
};
int type;

int main(){
    cin >> N >> Q;
    BIT2D bb;
    bb.init(N,N);
    for(int i=1;i<=N;i++){
        cin >> S;
        for(int j=0;j<N;j++) {
            if(S[j] == '*'){
                grid[i][j+1] = 1;
                bb.modify(i,j+1,1);
            }
        }
    }

    while(Q--){
        cin >> type;
        int x1,y1,x2,y2;
        if(type == 1){
            cin >> y1 >> x1;
            if(grid[y1][x1] == 1){
                grid[y1][x1] = 0;
                bb.modify(y1,x1,-1);
            }
            else{
                grid[y1][x1] = 1;
                bb.modify(y1,x1,1);
            }
        }
        else{
            cin >> y1 >> x1 >> y2 >> x2;
            cout << bb.query(y2,x2) - bb.query(y2,x1-1) - bb.query(y1-1,x2) + bb.query(y1-1,x1-1) << endl;
        }
    }
}
