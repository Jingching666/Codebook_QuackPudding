/*
自己朋友的朋友也是自己的朋友
自己朋友的敵人也是自己的敵人
自己敵人的朋友也是自己的敵人
• 自己敵人的敵人就是自己的朋友
今天有依序有一些指令列在下方,告訴你哪兩位獸娘彼此間是朋友,哪兩位間
是敵人,以及調查兩位獸娘間的關係是朋友或是敵人。如果遇到有衝突的指令
的話,請無視這一條指令。
1. you are friends a b:指定 a b 是朋友
2. you are enemies ab:指定 a b 是敵人
3. are you friendsab:詢問 a b 是否為朋友
4. are you enemies ab:詢問a, b 是否為敵人
*/
// Disjoint Set Union (Union-Find)
// Each person x has:
//   x       : friends of x
//   x + N   : enemies of x

#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent;

    // Initialize DSU with size n
    DSU(int n) : parent(n) {
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    // Find root with path compression
    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    // Union two sets
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a != b)
            parent[a] = b;
    }

    // Check if two elements are in the same set
    bool same(int a, int b) {
        return find(a) == find(b);
    }
};

int main() {
    int N, Q;
    cin >> N >> Q;

    DSU dsu(2 * N + 1);

    while (Q--) {
        int type, a, b;
        cin >> type >> a >> b;

        if (type == 1) {
            // you are friends a b
            if (dsu.same(a, b + N)) continue; // contradiction
            dsu.unite(a, b);
            dsu.unite(a + N, b + N);
        }

        else if (type == 2) {
            // you are enemies a b
            if (dsu.same(a, b)) continue; // contradiction
            dsu.unite(a, b + N);
            dsu.unite(a + N, b);
        }

        else if (type == 3) {
            // are you friends a b
            cout << (dsu.same(a, b) ? "Yes\n" : "No\n");
        }

        else if (type == 4) {
            // are you enemies a b
            cout << (dsu.same(a, b + N) ? "Yes\n" : "No\n");
        }
    }
}

/*
4 7
1 1 2
2 2 3
1 1 3
4 1 3
2 1 4
4 4 2
3 4 3
*/
