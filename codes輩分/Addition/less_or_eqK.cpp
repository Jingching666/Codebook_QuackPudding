#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 1919810513;

using Matrix = vector<vector<ll>>;

Matrix mul(const Matrix &A, const Matrix &B) {
    int n = A.size();
    Matrix C(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) if (A[i][k]) {
            for (int j = 0; j < n; j++) {
                C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
            }
        }
    }
    return C;
}

Matrix mat_pow(Matrix base, long long exp) {
    int n = base.size();
    Matrix res(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++) res[i][i] = 1;

    while (exp) {
        if (exp & 1) res = mul(res, base);
        base = mul(base, base);
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    ll K;
    cin >> N >> M >> K;

    // A 是 NxN 鄰接矩陣
    Matrix A(N, vector<ll>(N, 0));
    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;
        A[u-1][v-1] = (A[u-1][v-1] + 1) % MOD;
    }

    // 構造 block matrix M = [A I; 0 I]
    int S = 2 * N;
    Matrix Mx(S, vector<ll>(S, 0));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            Mx[i][j] = A[i][j];      // A block
            Mx[i][j+N] = (i==j);     // I block
            Mx[i+N][j+N] = (i==j);   // I block
        }
    }

    // ^ K + 1 -> I + A1 + A2 .. AK
    Matrix MK = mat_pow(Mx, K+1);

    // 取右上角 N×N 區塊 (含 I + A + ... + A^K)
    Matrix Ssum(N, vector<ll>(N, 0));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            // - I
            ll val = MK[i][j+N];
            if (i == j) val = (val - 1 + MOD) % MOD;
            Ssum[i][j] = val;
        }
    }

    // 輸出
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << Ssum[i][j] << (j+1==N ? '\n' : ' ');
        }
    }
}

/*
3 4 3
3 2
2 1
1 3
2 3
*/
