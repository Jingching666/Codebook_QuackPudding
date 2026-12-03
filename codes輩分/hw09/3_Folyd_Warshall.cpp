#include<iostream>
#include<vector>
#include<climits>
#include<algorithm>
using namespace std;

long long n,m,q,a,b,c;
vector<vector<int>> adj;
vector<vector<long long>> A;
int main(){
    cin >> n >> m >> q;
    A = vector<vector<long long>>(n+1,vector<long long>(n+1,1e12));
    for(int i=1;i<=n;i++) A[i][i] = 0;
    for(int i=0;i<m;i++){
        cin >> a >> b >> c;
        A[a][b] = min(A[a][b], c);
        A[b][a] = min(A[b][a], c);
    }

    for(int k=1;k<=n;k++){
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                if(A[i][j] > A[i][k] + A[k][j]) A[i][j] = A[i][k] + A[k][j];
            }
        }
    }
    while(q--){
        cin >> a >> b;
        if(A[a][b] == 1e12) A[a][b] = -1;
        cout << A[a][b] << endl;
    }
}
