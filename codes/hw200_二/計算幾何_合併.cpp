#include<iostream>
#include<vector>
#include<algorithm>
#include<set>
#include<cmath>
#include<queue>
#include<iomanip>
#include<numeric>
// for fix, precision

using namespace std;
using ll = long long;

// ===== 基本向量 =====
struct PT {
    double x, y;
    PT(double x = 0, double y = 0) : x(x), y(y) {}
    PT operator+(const PT &b) const { // 相加
        return PT(x + b.x, y + b.y);
    }
    PT operator-(const PT &b) const { // 相減
        return PT(x - b.x, y - b.y);
    }
    PT operator*(double b) const { // 放大
        return PT(x * b, y * b);
    }
    PT operator/(double b) const { // 縮小
        return PT(x / b, y / b);
    }
    double dot(const PT &b) const { // 內積
        return x * b.x + y * b.y;
    }
    double cross(const PT &b) const { // 外積 det
        return x * b.y - y * b.x;
    }
    double abs2() const{
        return x*x + y*y;
    }
};

bool x_cmp(const PT &a, const PT & b) {
    return (a.x < b.x) || (a.x == b.x && a.y < b.y);
}

// ===== 極角排序 =====
int sign(const PT &p) { return (p.y == 0 ? p.x : p.y) < 0; }
bool angle_cmp(const PT &a, const PT &b) {
    return sign(a) < sign(b) || (sign(a) == sign(b) && a.cross(b) > 0);
}

// ===== 共線 / 在線段上 / 方向 =====
// 共線 : 內積等於 0
bool collinearity(const PT &p1, const PT &p2, const PT &p3) {
    return (p1 - p3).cross(p2 - p3) == 0;
}
// 已知共線 , p3在p1,p2之間
bool btw(const PT &p1, const PT &p2, const PT &p3){
    return (p1 - p3).dot(p2 - p3) <= 0;
}
// 確定共線，再內積 -> p3 在 p1,p2之間
bool pointOnSegment(const PT &p1, const PT &p2, const PT &p3) {
    return collinearity(p1, p2, p3) && btw(p1,p2,p3);
}
// 有向面積正負
int ori(const PT &p1, const PT &p2, const PT &p3) {
    double a = (p2 - p1).cross(p3 - p1);
    if (a == 0) return 0;
    return a > 0 ? 1 : -1;
}

// ===== 面積 =====
// 簡單多邊形面積 (鞋帶公式)
double area(const vector<PT> &Polygon) {
    if (Polygon.size() <= 1)
        return 0;
    double ans = 0;
    for (auto a = --Polygon.end(), b = Polygon.begin(); b != Polygon.end(); a = b++)
    ans += a->cross(*b);
    return ans / 2;
}

// • 若簡單多邊形的所有頂點都在整數點上
// • 設邊上的整數點數為 𝑏
// • 多邊形內部的整數點數為 𝑖
// • 多邊形面積為 𝐴
// • 則：
// A = i + b/2 - 1

// 鞋帶 + 皮克，求內部點數量 (整數點)
long long area2(const vector<PT>& polygon) {
    int n = polygon.size();
    long long ans = 0;

    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        ans += polygon[i].x * polygon[j].y
             - polygon[i].y * polygon[j].x;
    }
    // 兩倍面積
    return abs(ans);
}
// 算 b
long long boundaryPoints(const vector<PT>& polygon) {
    int n = polygon.size();
    long long b = 0;

    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;

        long long dx = abs(polygon[j].x - polygon[i].x);
        long long dy = abs(polygon[j].y - polygon[i].y);

        b += gcd(dx, dy);
    }

    return b;
}
// 算 i
long long interiorPoints(const vector<PT>& polygon) {
    long long A2 = area2(polygon);
    long long b = boundaryPoints(polygon);

    return (A2 - b + 2) / 2;
}

// ===== 點與多邊形 =====
// p 點是否在簡單多邊形內，是的話回傳 1、在邊上回傳 -1、否則回傳 0
// 邊是 P0P1 , P1P2 ... Pn-1Pn PnP0
int pointInPolygon(const vector<PT> &Polygon, const PT &p) {
    int ans = 0;
    for (auto a = --Polygon.end(), b = Polygon.begin();
    b != Polygon.end();
    a = b++) {
        if (pointOnSegment(*a,*b, p))
            return -1;

        // 用 p 射出無限向右延伸的射線
        // p 無限長 看交點是否在右側 (px < new x)
        if ((a->y > p.y) != (b->y > p.y) &&
        p.x < b->x + (a->x - b->x) * (p.y - b->y) / (a->y - b->y)) {
            ans = !ans;
        }
    }
    return ans;
}

// 點 p 到直線 ab 的距離，a != b
double pointLineDist(PT p, PT a, PT b){
    return abs((b-a).cross(p-a))/dist(a,b);
}

// 點 p 到線段 ab 的距離
double pointSegDist(PT p, PT a, PT b){
    if((p-a).dot(b-a) <= 0) return dist(p,a);
    if((p-b).dot(a-b) <= 0) return dist(p,b);
    return pointLineDist(p,a,b);
}

// 點是否在凸包內 O(log n)
// 1: 內部, -1: 邊界, 0: 外部
// 凸包必須為逆時針(CCW)，不含重複點及邊上中間共線點
int point_in_convex(const vector<PT> &ConvexHull, const PT &p) {
    int n = ConvexHull.size();

    if(n == 0) return 0;
    if(n == 1)
        return pointOnSegment(ConvexHull[0], ConvexHull[0], p) ? -1 : 0;
    if(n == 2)
        return pointOnSegment(ConvexHull[0], ConvexHull[1], p) ? -1 : 0;

    PT o = ConvexHull[0];

    // 判斷是否超出左右兩側
    auto a1 = (ConvexHull[1] - o).cross(p - o);
    auto a2 = (ConvexHull[n-1] - o).cross(p - o);

    if(a1 < 0 || a2 > 0) return 0;

    // 特別處理凸包第一條邊及最後一條邊
    if(a1 == 0)
        return pointOnSegment(o, ConvexHull[1], p) ? -1 : 0;
    if(a2 == 0)
        return pointOnSegment(o, ConvexHull[n-1], p) ? -1 : 0;

    // 二分搜尋所在的三角形
    int l = 1, r = n-1;
    while(r-l > 1){
        int m = (l+r)/2;

        if((ConvexHull[m]-o).cross(p-o) >= 0)
            l = m;
        else
            r = m;
    }

    // 判斷是否超出三角形的外側邊
    auto res = (ConvexHull[r]-ConvexHull[l])
                .cross(p-ConvexHull[l]);

    if(res > 0) return 1;
    if(res == 0) return -1;
    return 0;
}

// ===== 線段 / 直線 =====
// 判斷 p1p2 , p3p4是否相交
bool seg_intersect(const PT &p1, const PT &p2, const PT &p3, const PT &p4) {
    int a123 = ori(p1, p2, p3);
    int a124 = ori(p1, p2, p4);
    int a341 = ori(p3, p4, p1);
    int a342 = ori(p3, p4, p2);
    if (a123 == 0 && a124 == 0) // 兩線段(4點) 共線
        return btw(p1, p2, p3) || btw(p1, p2, p4) || btw(p3, p4, p1) || btw(p3, p4, p2);
    else if (a123 * a124 <= 0 && a341 * a342 <= 0)
        return true;
    return false;
}

// 兩直線交點 (若只要看線段，要先判斷是否相交)

PT intersect(const PT &p1, const PT &p2, const PT &p3, const PT &p4) {
    double a123 = (p2 - p1).cross(p3 - p1);
    double a124 = (p2 - p1).cross(p4 - p1);

    if(a123 == a124) exit(1); // 平行無交點

    return (p4 * a123 - p3 * a124) / (a123 - a124);
}

// ===== 凸包 =====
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

// ===== 旋轉卡尺 =====
// 最遠點對
double rotatingClaiper(vector<PT> ConvexHull) { // 計算最遠點對距離的平方
    int n = ConvexHull.size(), t = 1;
    double ans = 0;
    ConvexHull.emplace_back(ConvexHull[0]); // 起點放在後面可以省略特判
    for (int i = 0; i < n; i++) {
        PT now = ConvexHull[i + 1] - ConvexHull[i]; // 當前這條線的方向向量
        // 找出距離邊 (i,i+1) 最遠的點 t
        while (now.cross(ConvexHull[t + 1] - ConvexHull[i]) >
        now.cross(ConvexHull[t] - ConvexHull[i]))
          t = (t + 1) % n;
        ans = max(ans, max((ConvexHull[i] - ConvexHull[t]).abs2(),
        (ConvexHull[i + 1] - ConvexHull[t + 1]).abs2()));
    }
    return ans;
}

// 旋轉卡尺，找離直線最遠的點 (n 點 q 條線)
int n,q;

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

bool query_angle_cmp(const query &l, const query &r) {
    PT a = l.p;
    PT b = r.p;
    return sign(a) < sign(b) || (sign(a) == sign(b) && a.cross(b) > 0);
}

// ===== 題目 main (原檔內容,用 #if 1 打開其中一個來測) =====

// --- 題目 : Stapler ---
// (原檔開頭有 #define int long long,要用的話放到最上面)
#if 0
int t;
double x1,y1,x2,y2;

signed main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    cin >> t;
    while(t--){
        long double a,b,c,d;
        cin >> x1 >> y1 >> x2 >> y2;
        PT p1(x1,y1), p2(x2,y1), p3(x1,y2), p4(x2,y2);
        vector<PT> rec;
        rec.push_back(p1);
        rec.push_back(p2);
        rec.push_back(p4);
        rec.push_back(p3);

        cin >> a >> b >> c >> d;
        PT l(a,b), r(c,d);
        if(pointInPolygon(rec,l) || pointInPolygon(rec,r)) cout << "STOP\n";
        else if(seg_intersect(l,r,p1,p2)) cout << "STOP\n";
        else if(seg_intersect(l,r,p1,p3))  cout << "STOP\n";
        else if(seg_intersect(l,r,p2,p4))  cout << "STOP\n";
        else if(seg_intersect(l,r,p3,p4))  cout << "STOP\n";
        else cout << "OK\n";
    }
}
#endif

// --- 題目 : 旋轉卡尺 n 點 q 條線 ---
#if 0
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
    sort(Q.begin(),Q.end(),query_angle_cmp);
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
#endif
