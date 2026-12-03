#include<iostream>
#include<vector>
#include<algorithm>
#include<map>
using namespace std;

int n,K,L,a,b;

struct DS{
    vector<int> parent;
    DS(int n){
        parent.resize(n+1);
        for(int i=0;i<=n;i++) parent[i] = i;
    }
    int get_root(int a){
        if(parent[a] == a) return a;
        int root = get_root(parent[a]);
        return parent[a] = root;
    }
    bool eq(int a,int b){return get_root(a) == get_root(b);}
    void uni(int a,int b){parent[get_root(a)] = get_root(b);}
};

map<pair<int,int>, int> cnt;

int main(){
    cin >> n >> K >> L;
    DS Rail(n),Hi(n);
    for(int i=0;i<K;i++){
        cin >> a >> b;
        Rail.uni(a,b);
    }
    for(int i=0;i<L;i++){
        cin >> a >> b;
        Hi.uni(a,b);
    }
    for(int i=1;i<=n;i++){
        a = Rail.get_root(i);
        b = Hi.get_root(i);
        cnt[{a,b}]++;
    }
    for(int i=1;i<=n;i++){
        a = Rail.get_root(i);
        b = Hi.get_root(i);
        cout << cnt[{a,b}] << " \n"[i==n];
    }
}
