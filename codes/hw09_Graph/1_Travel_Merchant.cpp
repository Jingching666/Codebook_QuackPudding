#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

const long long INF = 1e18;

vector<vector<long long>> adj;
vector<vector<long long>> buy;
vector<vector<long long>> sell;

long long n,m,k,a,b,w;

vector<vector<long long>> Floyd(vector<vector<long long>>& in){
    vector<vector<long long>> out = in;
    // for(int i=0;i<=n;i++) out[i][i] = 0;

    for(int k=1;k<=n;k++){
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                out[i][j] = min(out[i][j], out[i][k] + out[k][j]);
            }
        }
    }
    return out;
}

int main(){
    cin >> n >> m >> k;
    adj.resize(n+1, vector<long long>(n+1, INF));
    vector<vector<long long>> profit(n+1, vector<long long>(n+1,0));
    buy = vector<vector<long long>>(n+1, vector<long long>(k+1,-1));
    sell = vector<vector<long long>>(n+1, vector<long long>(k+1,-1));
    for(int i=1;i<=n;i++){
        for(int j=1;j<=k;j++){
            cin >> a >> b;
            buy[i][j] = a;
            sell[i][j] = b;
        }
    }

    for(int i=0;i<m;i++){
        cin >> a >> b >> w;
        adj[a][b] = min(adj[a][b], w);
    }

    vector<vector<long long>> time = Floyd(adj); // P/T > R -> RT - P < 0

    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            for(int pk = 1; pk <= k ; pk++){
                if(buy[i][pk] != -1 && sell[j][pk] != -1) profit[i][j] = max(profit[i][j] , (sell[j][pk] - buy[i][pk]) );
            }
        }
    }

    long long l = 1;
    long long r = 1e9;
    while(l <= r){
        long long mid = l + (r-l) / 2;
        //cout << l << " , " << r << endl;
        vector<vector<long long>> check = time;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                check[i][j] = (check[i][j] == INF ? INF : check[i][j] * mid - profit[i][j]);
            }
        }
        vector<vector<long long>> Reward = Floyd(check);
        bool f = false;
        for(int i=1;i<=n;i++){
            if(Reward[i][i] <= 0) f = true;
        }
        if(f) l = mid + 1;
        else r = mid - 1;
    }
    cout << r << "\n";
}
