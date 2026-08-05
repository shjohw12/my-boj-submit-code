#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
constexpr ll inf = 0x3f3f3f3f3f3f3f3f;
constexpr ll minf = 0xc0c0c0c0c0c0c0c0;


using ld = long double;
#define double ld
#define x first
#define y second
constexpr double eps = 1e-12;
constexpr double PI = M_PI;

template<typename T>
using Point = pair<T, T>;

template<typename T>
Point<T> operator+(Point<T> l, Point<T> r) { return { l.x + r.x, l.y + r.y }; }

template<typename T>
Point<T> operator-(Point<T> l, Point<T> r) { return { l.x - r.x, l.y - r.y }; }

template<typename T>
Point<T> operator*(Point<T> l, T r) { return { l.x * r, l.y * r }; }

template<typename T>
Point<T> operator/(Point<T> l, T r) { return { l.x / r, l.y / r }; }

template<typename T>
T operator*(Point<T> l, Point<T> r) { return l.x * r.y - l.y * r.x; }

template<typename T>
T dot(Point<T> l, Point<T> r) { return l.x * r.x + l.y * r.y; }

template<typename T>
int ccw(Point<T> a, Point<T> b, Point<T> c) {
    T d = (b - a) * (c - a);
    return d < 0 ? -1 : d > 0;
    // return d < -eps ? -1 : d > eps;
}

template<typename T>
int ang(Point<T> a, Point<T> b, Point<T> c) {
    T d = dot(a - b, c - b);
    return d < 0 ? -1 : d > 0;
    // return d < -eps ? -1 : d > eps;
}

template<typename T>
T dist2(Point<T> a, Point<T> b) {
    return dot(a - b, a - b);
}

// 점 A, 선분 BC 최단거리
template<typename T>
double line_dist(Point<T> a, Point<T> b, Point<T> c) {
    if (ang(a, b, c) == -1) {
        return sqrt(dist2(a, b));
    }
    if (ang(a, c, b) == -1) {
        return sqrt(dist2(a, c));
    }
    return abs((b - a) * (c - a)) / sqrt(dist2(b, c));
}

template<typename T>
bool intersect(Point<T> a, Point<T> b, Point<T> c, Point<T> d) {
    // AB를 기준으로 C의 위치
    int c1 = ccw(a, b, c);
    // AB를 기준으로 D의 위치
    int c2 = ccw(a, b, d);

    // 네 점이 일직선 위에 있는 경우
    if (c1 == 0 && c2 == 0) {
        if (a > b) {
            swap(a, b);
        }
        if (c > d) {
            swap(c, d);
        }
        // A C B D 또는 C A D B 또는 A C D B 또는 C A B D 순서이면 교차
        // B == C 또는 A == D 이면 한 점에서 만난다
        return c <= b && a <= d;
    }

    // CD를 기준으로 A의 위치
    int c3 = ccw(c, d, a);
    // CD를 기준으로 B의 위치
    int c4 = ccw(c, d, b);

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
using Point3 = pair<pair<T, T>, T>;

template<typename T>
Point3<T> operator+(Point3<T> l, Point3<T> r) { return { { l.x.x + r.x.x, l.x.y + r.x.y }, l.y + r.y }; }

template<typename T>
Point3<T> operator-(Point3<T> l, Point3<T> r) { return { { l.x.x - r.x.x, l.x.y - r.x.y }, l.y - r.y }; }

template<typename T>
Point3<T> operator*(Point3<T> l, T r) { return { { l.x.x * r, l.x.y * r }, l.y * r }; }

template<typename T>
Point3<T> operator/(Point3<T> l, T r) { return { { l.x.x / r, l.x.y / r }, l.y / r }; }

template<typename T>
Point3<T> operator*(Point3<T> l, Point3<T> r) {
    return { { l.x.y * r.y - l.y * r.x.y, -l.x.x * r.y + l.y * r.x.x }, l.x.x * r.x.y - l.x.y * r.x.x };
}

template<typename T>
T dot(Point3<T> l, Point3<T> r) { return l.x.x * r.x.x + l.x.y * r.x.y + l.y * r.y; }

template<typename T>
Point<T> project(Point3<T> p) {
    return { p.x.x / p.y, p.x.y / p.y };
}

template<typename T>
T dist2(Point3<T> a, Point3<T> b) {
    return dot(a - b, a - b);
}


bool ckmax(int &a, int b) {
    if (a < b) {
        a = b;
        return true;
    }
    return false;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int TC; cin >> TC;

    while (TC--) {
        int n; cin >> n;
        vector<Point<int>> A(n);
        for (auto &i : A) {
            cin >> i.x >> i.y;
        }

        swap(A[0], *min_element(all(A)));
        sort(A.begin() + 1, A.end(), [&](Point<int> l, Point<int> r) {
            int d = ccw(A[0], l, r);
            return d ? d > 0 : l < r;
        });

        vector<Point<int>> hull;

        for (auto i : A) {
            while (sz(hull) >= 2 && ccw(hull[sz(hull) - 2], hull.back(), i) <= 0) {
                hull.pop_back();
            }
            hull.push_back(i);
        }

        int mx = 0;
        Point<int> p, q;

        for (int i = 0, j = 1; j < sz(hull);) {
            if (ckmax(mx, dist2(hull[i], hull[j]))) {
                p = hull[i], q = hull[j];
            }
            if (ccw(pi(0, 0), hull[i + 1] - hull[i], hull[j] - hull[(j + 1) % sz(hull)]) == 1) {
                ++i;
            }
            else {
                ++j;
            }
        }

        cout << p.x << ' ' << p.y << ' ' << q.x << ' ' << q.y << '\n';
    }




    return 0;
}