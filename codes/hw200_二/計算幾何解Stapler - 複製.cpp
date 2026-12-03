#include<iostream>
#include<vector>

#define int long long
using namespace std;

int t;
double x1,y1,x2,y2;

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
    double cross(const PT &b) const { // 外積
        return x * b.y - y * b.x;
    }
};

// 極角排序
int sign(const PT &p) { return (p.y == 0 ? p.x : p.y) < 0; }
bool angle_cmp(const PT &a, const PT &b) {
    return sign(a) < sign(b) || (sign(a) == sign(b) && a.cross(b) > 0);
}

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

// 簡單多邊形面積 (鞋帶公式)
double area(const vector<PT> &Polygon) {
    if (Polygon.size() <= 1)
        return 0;
    double ans = 0;
    for (auto a = --Polygon.end(), b = Polygon.begin(); b != Polygon.end(); a = b++)
    ans += a->cross(*b);
    return ans / 2;
}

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

// 有向面積正負
int ori(const PT &p1, const PT &p2, const PT &p3) {
    double a = (p2 - p1).cross(p3 - p1);
    if (a == 0) return 0;
    return a > 0 ? 1 : -1;
}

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
