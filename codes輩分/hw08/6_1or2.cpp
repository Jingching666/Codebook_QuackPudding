#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

vector<int> parent;
vector<int> rec;
int get_root(int a){
    if(parent[a] == a) return a;
    int root = get_root(parent[a]);
    return parent[a] = root;
}
bool eq(int a,int b){return get_root(a) == get_root(b);}
void uni(int a,int b){parent[get_root(a)] = get_root(b);}

int n,q,ans;
int main(){
    cin >> n >> q;
    parent.resize(n+1);
    rec.resize(n+1);
    for(int i=0;i<=n;i++){
        parent[i] = i;
    }

    while(q--){
        int x,y,z;
        cin >> x >> y >> z;
        uni(x,y);
    }
    for(int i=1;i<=n;i++){
        int now = get_root(i);
        //cout << now;
        if(!rec[now]){
            rec[now] = 1;
            ans++;
        }
    }
    cout << ans << endl;
}
