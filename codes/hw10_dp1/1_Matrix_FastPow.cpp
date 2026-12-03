#include<iostream>
#include<array>
#define Matrix array< array <long long , 102>, 102>
using namespace std;
const int mod = 1e9 + 7;

int n,m,k,a,b;
Matrix O;

Matrix mul(Matrix A, Matrix B){
    Matrix C;

    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            C[i][j] = 0;
            for(int cc=1;cc<=n;cc++){
                C[i][j] = (C[i][j] + A[i][cc]*B[cc][j]%mod) %mod;
            }
        }
    }
    return C;
}

Matrix fast_pow(Matrix A, int exp){
    Matrix C;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            if(i!=j) C[i][j] = 0;
            else C[i][j] = 1;
        }
    }

    while(exp){
        if(exp & 1) C = mul(C,A);
        exp >>= 1;
        A = mul(A,A);
    }
    return C;
}

int main(){
    cin >> n >> m >> k;
    for(int i=0;i<m;i++){
        cin >> a >> b;
        O[a][b]++;
    }
    Matrix ans = fast_pow(O,k);
    cout << ans[1][n];
}
