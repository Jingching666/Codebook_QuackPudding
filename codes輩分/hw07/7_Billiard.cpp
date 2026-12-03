#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

static inline int64 mod_norm(int64 a, int64 mod){
    a %= mod;
    if(a < 0) a += mod;
    return a;
}

static inline int64 exgcd(int64 a, int64 b, int64 &x, int64 &y){
    if(b==0){ x=1; y=0; return a; }
    int64 x1,y1;
    int64 g = exgcd(b, a%b, x1, y1);
    x = y1;
    y = x1 - (a/b)*y1;
    return g;
}

// solve t = a (mod n), t = b (mod m), return (ok, t0, lcm)
// gives smallest non-negative solution t0
static inline bool crt2(int64 a, int64 n, int64 b, int64 m, int64 &t0, int64 &lcm){
    // n,m > 0
    int64 x,y;
    int64 g = exgcd(n, m, x, y);
    int64 diff = b - a;
    if(diff % g != 0) return false;
    int64 n_g = n / g;
    int64 m_g = m / g;

    // t = a + n * k
    // n*k ¡Ý diff (mod m)
    // (n/g)*k ¡Ý diff/g (mod m/g)
    int64 rhs = diff / g;
    int64 inv = mod_norm(x, m_g); // x is inverse of n mod m up to g
    int64 k = mod_norm(rhs * inv, m_g);
    __int128 t = (__int128)a + (__int128)n * k;
    lcm = n_g * m; // n/g * m
    t0 = (int64)(t % lcm);
    if(t0 < 0) t0 += lcm;
    return true;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while(T--){
        int64 n,m,x,y;
        int vx, vy;
        cin >> n >> m >> x >> y >> vx >> vy;

        // axis-parallel special cases
        if(vx == 0){
            // x constant: must be on a vertical side to ever reach a pocket
            if(x != 0 && x != n){
                cout << -1 << "\n";
                continue;
            }
            // moving along y, will hit y=0 or y=m
            if(vy == 0){
                cout << -1 << "\n";
                continue;
            }
            // reflection in 1D: will always eventually hit an end
            // if vy>0 -> first hit m; vy<0 -> first hit 0
            cout << x << " " << (vy > 0 ? m : 0) << "\n";
            continue;
        }
        if(vy == 0){
            // y constant: must be on a horizontal side to ever reach a pocket
            if(y != 0 && y != m){
                cout << -1 << "\n";
                continue;
            }
            // moving along x, will hit x=0 or x=n
            cout << (vx > 0 ? n : 0) << " " << y << "\n";
            continue;
        }

        // diagonal cases (vx,vy in {-1,1})
        // unfold: position after time t:
        // X = x + vx*t, Y = y + vy*t
        // pocket when X ¡Ý px (mod 2n) where px in {0, n} but with parity expansion:
        // actually endpoints correspond to residues 0 or n modulo 2n
        // same for Y modulo 2m
        int64 Lx = 2*n;
        int64 Ly = 2*m;

        // candidate residues for x-target:
        // wanting actual x=0 corresponds to unfolded residue 0 mod 2n
        // wanting actual x=n corresponds to unfolded residue n mod 2n
        // similarly for y.
        // For each corner (cx,cy) in {(0,0),(0,m),(n,0),(n,m)}:
        // set target residues rx in {0,n}, ry in {0,m}, solve:
        // x + vx*t ¡Ý rx (mod 2n)
        // y + vy*t ¡Ý ry (mod 2m)
        // choose minimal non-negative t; if none for all corners -> -1
        struct Ans{ bool ok=false; __int128 t=0; int64 px=0, py=0; };
        Ans best;

        auto upd = [&](int64 cornerx, int64 cornery, int64 t){
            if(t < 0) return;
            if(!best.ok || (__int128)t < best.t){
                best.ok = true;
                best.t = t;
                best.px = cornerx;
                best.py = cornery;
            }
        };

        vector<pair<int64,int64>> corners = {{0,0},{0,m},{n,0},{n,m}};

        for(auto [cx,cy]: corners){
            int64 rx = (cx==0 ? 0 : n);
            int64 ry = (cy==0 ? 0 : m);

            // Solve x + vx*t ¡Ý rx (mod 2n) => vx*t ¡Ý rx - x
            // since vx is ¡Ó1, t ¡Ý vx*(rx-x) (mod 2n)
            int64 ax = mod_norm((int64)vx * (rx - x), Lx);

            int64 ay = mod_norm((int64)vy * (ry - y), Ly);

            int64 t0,lcm;
            if(crt2(ax, Lx, ay, Ly, t0, lcm)){
                // ensure t0 corresponds to positive duration (always true since start not pocket)
                upd(cx, cy, t0);
            }
        }

        if(!best.ok){
            cout << -1 << "\n";
        }else{
            cout << best.px << " " << best.py << "\n";
        }
    }
    return 0;
}
