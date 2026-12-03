#include<iostream>
#include<vector>
#include<algorithm>
#include<set>
#include<cmath>
#include<queue>
#include<iomanip>
// for fix, precision

// 旋轉卡尺，找離直線最遠的點
using namespace std;
using ll = long long;

int n,q;
struct PT {
    double x, y;
    PT( double x = 0, double y = 0) : x(x), y(y) {}
    PT operator+(const PT &b) const { // 相加
      return PT(x + b.x, y + b.y);
    }
    PT operator-(const PT &b) const { // 相減
      return PT(x - b.x, y - b.y);
    }
    PT operator*(long double b) const { // 放大
      return PT(x * b, y * b);
    }
    PT operator/(long double b) const { // 縮小
      return PT(x / b, y / b);
    }
    double dot(const PT &b) const { return x * b.x + y * b.y; }
    double cross(const PT &b) const {return x * b.y - y * b.x;}//外積 det
    double abs2() const{
        return x*x + y*y;
    }
};

bool x_cmp(const PT &a, const PT & b) {
    return (a.x < b.x) || (a.x == b.x && a.y < b.y);
}

// O(nlogn)
vector<PT> getConvexHull(vector<PT> Points) { // 找出凸包(上面的點)
    sort(Points.begin(), Points.end(), x_cmp);
    vector<PT> ans;
    int m = 0, t = 1;
    auto addPoint = [&](const PT &p) {
        while (m > t && (ans[m - 1] - ans[m - 2]).cross(p - ans[m - 2]) <= 0)
          ans.pop_back(), --m;
        ans.emplace_back(p);
        ++m;
    };
    for (size_t i = 0; i < Points.size(); ++i) addPoint(Points[i]);
    t = m;
    for (int i = int(Points.size()) - 2; i >= 0; --i) addPoint(Points[i]);
    if (Points.size() > 1) ans.pop_back();
    return ans;
}

struct query{
    PT p;
    ll c;
    int idx;
    long double ans;
};

// 最遠點對
void rotatingClaiper(vector<PT> ConvexHull,vector<query> &Q, int f) { // 計算最遠點對距離的平方
    int n = ConvexHull.size();
    // 第一個要暴力搜
    PT firstNow = Q[0].p * f;
    PT firstCur;

    if (firstNow.x != 0) {
        firstCur.x = 0;
        firstCur.y = Q[0].c * f / firstNow.x;
    } else {
        firstCur.y = 0;
        firstCur.x = -Q[0].c * f / firstNow.y;
    }

    int t = 0;

    for (int j = 1; j < n; ++j) {
        if (firstNow.cross(ConvexHull[j] - firstCur) >
            firstNow.cross(ConvexHull[t] - firstCur)) {
            t = j;
        }
    }
    // 考慮 ax + by + c , |-ax-by-c|
    for (int i = 0; i < q; i++) {

        PT now = Q[i].p; // 當前這條線的方向向量
        now = now*f;
        PT cur; // 線上一點 (0, -c/b)
        if(now.x != 0){
            cur.x = 0;
            cur.y = Q[i].c*f / now.x;
        }
        else{
            cur.y = 0;
            cur.x = -Q[i].c *f/ now.y; // (-c/a, 0)
        }

        int next = (t + n + 1) % n;
        // 找出距離線 最遠的點 t , 利用線上一點作外積
        while (now.cross(ConvexHull[next] - cur) >
        now.cross(ConvexHull[t] - cur)){
            t = next;
            next = (t + n + 1) % n;
        }


        // t cur 到法向量的正射影長，點到直線的距離
        PT Fa(now.y, -now.x); // (a,b)
        PT tc = ConvexHull[t] - cur;

        long double d = abs(tc.dot(Fa) / sqrt(Fa.abs2())); // d = a.b/|b| = acos
        Q[i].ans = max(Q[i].ans, d);

    }
    return;
}


int sign(const PT &p) { return (p.y == 0 ? p.x : p.y) < 0; }
bool angle_cmp(const query &l, const query &r) {
    PT a = l.p;
    PT b = r.p;
    return sign(a) < sign(b) || (sign(a) == sign(b) && a.cross(b) > 0);
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin >> n >> q;
    vector<PT> points;

    for(int i=0;i<n;i++){
        int a,b;
        cin >> a >> b;
        PT p(a,b);
        points.push_back(p);
    }

    vector<PT> ConvexHull = getConvexHull(points);

    vector<query> Q;
    for(int i=0;i<q;i++){
        int a,b,c;
        cin >> a >> b >> c;
        PT p(-b,a);
        Q.push_back({p,c,i,0});
    }
    sort(Q.begin(),Q.end(),angle_cmp);
    rotatingClaiper(ConvexHull,Q,1);
    rotatingClaiper(ConvexHull,Q,-1);

    vector<long double> ans(q);
    for(int i=0;i<q;i++){
        ans[Q[i].idx] = Q[i].ans;
    }

    for(int i=0;i<q;i++){
        cout << fixed << setprecision(9) << ans[i] << "\n";
    }
}
