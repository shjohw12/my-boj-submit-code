#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


using ld = long double;
#define double ld
#define x first
#define y second
const double eps = 1e-12;
const double PI = acos(-1);

template<typename T>
using Point = pair<T,T>;

template<typename T>
Point<T> operator+(Point<T> l, Point<T> r) { return Point<T>(l.x + r.x, l.y + r.y); }

template<typename T>
Point<T> operator-(Point<T> l, Point<T> r) { return Point<T>(l.x - r.x, l.y - r.y); }

template<typename T>
Point<T> operator*(Point<T> l, T r) { return Point<T>(l.x * r, l.y * r); }

template<typename T>
Point<T> operator/(Point<T> l, T r) { return Point<T>(l.x / r, l.y / r); }

template<typename T>
T operator*(Point<T> l, Point<T> r) { return l.x * r.y - l.y * r.x; }

template<typename T>
T dot(Point<T> l, Point<T> r) { return l.x * r.x + l.y * r.y; }

template<typename T>
int ccw(Point<T> a, Point<T> b, Point<T> c) {
    T d = (b-a) * (c-a);
    // return d < 0 ? -1 : d > 0;
    return d < -eps ? -1 : d > eps;
}

template<typename T>
int ang(Point<T> a, Point<T> b, Point<T> c) {
    T d = dot(a-b, c-b);
    // return d < 0 ? -1 : d > 0;
    return d < -eps ? -1 : d > eps;
}

template<typename T>
T dist2(Point<T> a, Point<T> b) {
    return dot(a-b, a-b);
}

// 점 A, 선분 BC 최단거리
template<typename T>
double line_dist(Point<T> a, Point<T> b, Point<T> c) {
    if (ang(a,b,c) == -1) return sqrt(dist2(a,b));
    if (ang(a,c,b) == -1) return sqrt(dist2(a,c));
    return abs((b-a) * (c-a)) / sqrt(dist2(b,c));
}

template<typename T>
bool intersect(Point<T> a, Point<T> b, Point<T> c, Point<T> d) {
    // AB를 기준으로 C의 위치
    int c1 = ccw(a,b,c);
    // AB를 기준으로 D의 위치
    int c2 = ccw(a,b,d);

    // 네 점이 일직선 위에 있는 경우
    if (!(c1 || c2)) {
        if (a > b) swap(a, b);
        if (c > d) swap(c, d);
        // A C B D 또는 C A D B 또는 A C D B 또는 C A B D 순서이면 교차
        // B == C 또는 A == D 이면 한 점에서 만난다
        return c <= b && a <= d;
    }

    // CD를 기준으로 A의 위치
    int c3 = ccw(c,d,a);
    // CD를 기준으로 B의 위치
    int c4 = ccw(c,d,b);

    // C,D가 AB를 기준으로 반대쪽에, A,B가 CD를 기준으로 반대쪽에 있으면 교차
    return c1 != c2 && c3 != c4;
}


// 2차원 점 (a,b)
// -> (a,b,1)
// 2차원 직선 ax + by + c = 0
// -> (a,b,c)

// 두 점을 지나는 직선
// l = p1 * p2

// 두 직선의 교점
// p = l1 * l2

template<typename T>
using Point3 = pair<pair<T,T>,T>;

template<typename T>
Point3<T> operator+(Point3<T> l, Point3<T> r) { return Point3<T>({l.x.x + r.x.x, l.x.y + r.x.y}, l.y + r.y); }

template<typename T>
Point3<T> operator-(Point3<T> l, Point3<T> r) { return Point3<T>({l.x.x - r.x.x, l.x.y - r.x.y}, l.y - r.y); }

template<typename T>
Point3<T> operator*(Point3<T> l, Point3<T> r) {
    return Point3<T>({l.x.y * r.y - l.y * r.x.y, -l.x.x * r.y + l.y * r.x.x}, l.x.x * r.x.y - l.x.y * r.x.x);
}

template<typename T>
T dot(Point3<T> l, Point3<T> r) { return l.x.x * r.x.x + l.x.y * r.x.y + l.y * r.y; }

template<typename T>
T dist2(Point3<T> a, Point3<T> b) {
    return dot(a-b, a-b);
}

template<typename T>
Point3<T> project(Point3<T> p) {
    return Point3<T>({p.x.x / p.y, p.x.y / p.y}, 1);
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);

    using Line = pair<Point<double>,Point<double>>;

    auto cross = [&](Line l, Line r) -> Point<double> {
        Point3<double> a = Point3<double>(l.x, 1) * Point3<double>(l.y, 1);
        Point3<double> b = Point3<double>(r.x, 1) * Point3<double>(r.y, 1);
        a = project(a*b);
        return {a.x.x, a.x.y};
    };

    while (1) {
        int n; cin>>n;
        if (n == 0) break;
        vector<Point<double>> A(n);
        for (auto &i : A) cin>>i.x>>i.y;

        double le = 0, ri = 1e4;

        for (int tt=50; tt; tt--) {
            double mid = (le+ri) * 0.5;

            deque<Line> dq;

            for (int i=0; i<n; i++) {
                Point<double> v = A[(i+1) % n] - A[i];

                Point<double> mv = {-v.y, v.x};

                mv = mv / hypot(mv.x, mv.y) * mid;

                Line cur = Line(A[i] + mv, A[(i+1) % n] + mv);

                // 뒤쪽 교점이 새로운 반평면에 포함되지 않음
                while (sz(dq) >= 2) {
                    Point<double> ret = cross(dq[sz(dq) - 2], dq.back());
                    if (ccw(cur.x, cur.y, ret) <= 0) dq.pop_back();
                    else break;
                }

                // 앞쪽 교점이 새로운 반평면에 포함되지 않음
                while (sz(dq) >= 2) {
                    Point<double> ret = cross(dq[0], dq[1]);
                    if (ccw(cur.x, cur.y, ret) <= 0) dq.pop_front();
                    else break;
                }

                // 새로운 반평면이 기존 반평면에 포함되지 않음
                if (sz(dq) >= 2) {
                    Point<double> ret = cross(dq.back(), cur);
                    if (ccw(dq[0].x, dq[0].y, ret) <= 0) continue;
                }

                dq.push_back(cur);
            }

            if (sz(dq) >= 3) {
                le = mid;
            }
            else {
                ri = mid;
            }
        }

        cout<<le<<'\n';
    }


    return 0;
}