#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

// Node -> degree, num

int n,a,b;
int root = 0,ans = 0;

vector<int> child[200002];

int dfs(int root,int parent){
    int M1 = 0;
    int M2 = 0;
    for(auto net : child[root]){
        if(net == parent) continue;
        int t = dfs(net, root);
        if(t > M1){
            M2 = M1;
            M1 = t;
        }
        else if(t > M2) M2 = t;
    }
    //cout << M1 + M2 << endl;
    ans = max(ans, M1+M2);

    //cout << root << " : " << M1 << " , " << M2 << endl;
    return M1 + 1;
}

int main(){
    cin >> n;
    root = n;

    for(int i=1;i<n;i++){
        cin >> a >> b;
        child[a].push_back(b);
        child[b].push_back(a);
    }
    dfs(root,0);
    cout << ans;
}
