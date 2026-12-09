#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

int n,q,a,b;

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

/*
void Union(int a, int b) {
int pa = find_root(a), pb = find_root(b);
if (rank[pa] > rank[pb])
swap(pa, pb);
parent[pa] = pb;
if (rank[pa] == rank[pb])
++rank[pb];
}
*/

int main(){
    cin >> n >> q;
    DS S(n);
    for(int i=0;i<q;i++){
        cin >> a >> b; // know al + ... + ar
        S.uni(a-1,b);
    }
    if(S.get_root(0) == S.get_root(n)) cout << "Yes\n";
    else cout << "No\n";
}
