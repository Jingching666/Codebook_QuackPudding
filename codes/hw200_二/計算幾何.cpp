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
    double dot(const PT &b) const { return x * b.x + y * b.y; }
    double cross(const PT &b) const {return x * b.y - y * b.x;}//外積 det
    double abs2() const{
        return x*x + y*y;
    }
};

bool btw(const PT &p1, const PT &p2, const PT &p3) { // 共線 3 btw 1,2
  return (p1 - p3).dot(p2 - p3) <= 0;
}

int sign(const PT &p) { return (p.y == 0 ? p.x : p.y) < 0; }
bool angle_cmp(const PT &a, const PT &b) {
  return sign(a) < sign(b) || (sign(a) == sign(b) && a.cross(b) > 0);
}
bool collinearity(const PT &p1, const PT &p2, const PT &p3) { //共線
  return (p1 - p3).cross(p2 - p3) == 0;
}

double area(const vector<PT> &Polygon) {
    if (Polygon.size() <= 1)
    return 0;
    double ans = 0;
    for (auto a = --Polygon.end(), b = Polygon.begin(); b != Polygon.end(); a = b++)
      ans += a->cross(*b);
    return ans / 2;
}

• 若簡單多邊形的所有頂點都在整數點上
• 設邊上的整數點數為 𝑏
• 多邊形內部的整數點數為 𝑖
• 多邊形面積為 𝐴
• 則：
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

long long interiorPoints(const vector<PT>& polygon) {
    long long A2 = area2(polygon);
    long long b = boundaryPoints(polygon);

    return (A2 - b + 2) / 2;
}

// 點是否在簡單多邊形內，是的話回傳 1、在邊上回傳 -1、否則回傳 0
int pointInPolygon(const vector<PT> &Polygon, const PT &p) { // 看奇樹根偶數
    int ans = 0;
    for (auto a = --Polygon.end(), b = Polygon.begin(); b != Polygon.end();
    a = b++) {
        if (pointOnSegment(*a,*b, p))
          return -1;
        if ((a->y > p.y) != (b->y > p.y) &&
        (p.x - b->x) < (a->x - b->x) * (p.y - b->y) / (a->y - b->y)) {
          ans = !ans;
        }
    }
    return ans;
}

bool seg_intersect(const PT &p1, const PT &p2, const PT &p3, const PT &p4) {
    int a123 = ori(p1, p2, p3);
    int a124 = ori(p1, p2, p4);
    int a341 = ori(p3, p4, p1);
    int a342 = ori(p3, p4, p2);
    if (a123 == 0 && a124 == 0) // 共線情況
      return btw(p1, p2, p3) || btw(p1, p2, p4) || btw(p3, p4, p1) || btw(p3, p4, p2);
    else if (a123 * a124 <= 0 && a341 * a342 <= 0)
      return true;
    return false;
}
// 兩直線交點
PT intersect(const PT &p1, const PT &p2, const PT &p3, const PT &p4) {
  double a123 = (p2 - p1).cross(p3 - p1);
  double a124 = (p2 - p1).cross(p4 - p1);
  return (p4 * a123 - p3 * a124) / (a123 - a124);
}

// 點是否在凸包內，是的話回傳 1、在邊上回傳 -1、否則回傳 0
int point_in_convex(const vector<PT> &ConvexHull, const point<T> &p) const {
    int l = 1, r = (int)ConvexHull.size() - 2;
    while (l <= r) {
        int m = (l + r) / 2;
        auto a1 = (ConvexHull[m] - ConvexHull[0]).cross(p - ConvexHull[0]);
        auto a2 = (ConvexHull[m + 1] - p[0]).cross(p - ConvexHull[0]);
        if (a1 >= 0 && a2 <= 0) {
          auto res = (ConvexHull[m + 1] - ConvexHull[m]).cross(p - ConvexHull[m]);
          return res > 0 ? 1 : (res >= 0 ? -1 : 0);
        }
        if (a1 < 0) r = m - 1;
        else l = m + 1;
    }
    return 0;
}

bool x_cmp(const PT &a, const PT & b) {
    return (a.x < b.x) || (a.x == b.x && a.y < b.y);
}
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
