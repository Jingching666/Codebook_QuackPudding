#include<iostream>
#include<array>
#include<algorithm>

#define ll long long
#define Matrix array<array<ll, 120> , 120>
using namespace std;
const int mod = 1919810513;

Matrix adj;
ll n,m,k,a,b;

Matrix mul(Matrix &l, Matrix &r){
    Matrix c;

    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            c[i][j] = 0;
            for(int k=1;k<=n;k++)
                c[i][j] = (c[i][j] + (l[i][k]*r[k][j])%mod)%mod;
        }
    }

    return c;
}

Matrix fast_pow(Matrix A, ll d){
    Matrix ans;
    for(int i=1;i<=n;i++) ans[i][i] = 1;
    for(ll i=1;i<=d;i <<= 1){ /// important long long
        if(d & i) ans = mul(ans,A);
        A = mul(A,A);
    }
    return ans;
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin >> n >> m >> k;
    for(int i=0;i<m;i++){
        cin >> a >> b;
        adj[a][b]++;
    }
    Matrix ans;
    ans = fast_pow(adj,k);

    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            cout << ans[i][j] << " \n"[j==n];
}

/*
A I
O I

<= K
*/
