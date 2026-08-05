// #pragma GCC optimize("Ofast")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
// #include<ext/rope>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
ostream &operator<<(ostream &os, pair<auto, auto> p) {
    return os << '(' << p.first << ' ' << p.second << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ' ' << get<3>(t) << ')';
}
ostream &operator<<(ostream &os, tuple<auto, auto, auto, auto, auto> t) {
    return os << '(' << get<0>(t) << ' ' << get<1>(t) << ' ' << get<2>(t) << ' ' << get<3>(t) << ' ' << get<4>(t) << ')';
}
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream &operator<<(ostream &os, C container) {
    os << '[';
    bool flag = false;
    for (auto x : container) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    return os << ']';
}
void debug_out() { cerr << endl; }
template<typename Head, typename... Tail>
void debug_out(Head H, Tail... T) {
    cerr << H;
    if (sizeof...(T)) {
        cerr << ", ";
    }
    debug_out(T...);
}
#define debug(...) cerr << #__VA_ARGS__ << " = ", debug_out(__VA_ARGS__)
#else
#define debug(...) 0xF
#endif






using ld = long double;
// #define double ld
const double eps = 1e-9;
const double PI = M_PI;

template<typename T>
inline int sgn(T x) { return x < 0 ? -1 : x > 0; }

template<typename T>
struct point {
    using P = point;
    T x, y;
    explicit point(T x = 0, T y = 0) : x(x), y(y) {}
    bool operator<(P p) const { return pair(x, y) < pair(p.x, p.y); }
    bool operator<=(P p) const { return pair(x, y) <= pair(p.x, p.y); }
    bool operator>(P p) const { return pair(x, y) > pair(p.x, p.y); }
    bool operator>=(P p) const { return pair(x, y) >= pair(p.x, p.y); }
    bool operator==(P p) const { return pair(x, y) == pair(p.x, p.y); }
    P operator+(P p) const { return P(x + p.x, y + p.y); }
    P operator-(P p) const { return P(x - p.x, y - p.y); }
    P operator*(T d) const { return P(x * d, y * d); }
    P operator/(T d) const { return P(x / d, y / d); }
    // cross product
    T operator*(P p) const { return x * p.y - y * p.x; }
    // dot product
    T dot(P p) const { return x * p.x + y * p.y; }
    T dist2() const { return x * x + y * y; }
    double dist() const { return sqrt(dist2()); }
    // angle to x-axis in interval [-pi, pi]
    double angle() const { return atan2(y, x); }
    // makes dist() = 1
    P unit() const { return *this / dist(); }
    // rotates +90 degrees
    P perp() const { return P(-y, x); }
    P normal() const { return perp().unit(); }
    // returns point rotated 'a' radians ccw around the origin
    P rotate(double a) const {
        return P(x * cos(a) - y * sin(a), x * sin(a) + y * cos(a));
    }
    friend ostream &operator<<(ostream &os, P p) {
        return os << "(" << p.x << "," << p.y << ")";
    }
    friend int ccw(P a, P b, P c) {
        return sgn((b - a) * (c - a));
    }
    friend int ccw(P a, P b, P c, P d) {
        return ccw(P(), b - a, d - c);
    }
    friend int ang(P a, P b, P c) {
        return sgn(dot(a - b, c - b));
    }
    friend double lineDist(P p, P a, P b) {
        return ((a - p) * (b - p)) / ((b - a).dist());
    }
    friend double segDist(P p, P a, P b) {
        if (ang(a, b, p) == -1) {
            return (a - p).dist();
        }
        if (ang(b, a, p) == -1) {
            return (b - p).dist();
        }
        return lineDist(p, a, b);
    }
    friend bool segInter(P a, P b, P c, P d) {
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
    friend vector<P> convexHull(vector<P> A) {
        vector<P> hull;

        swap(A[0], *min_element(all(A)));
        sort(A.begin() + 1, A.end(), [&](P l, P r) {
            int d = ccw(A[0], l, r);
            return d ? d == 1 : l < r;
        });

        for (auto p : A) {
            while (sz(hull) >= 2 && ccw(hull[sz(hull) - 2], hull.back(), p) <= 0) {
                hull.pop_back();
            }
            hull.push_back(p);
        }

        return hull;
    }
    friend pair<vector<P>, vector<P>> convexHull2(vector<P> A) {
        vector<P> uhull, dhull;

        sort(all(A));

        for (auto p : A) {
            while (sz(uhull) >= 2 && ccw(uhull[sz(uhull) - 2], uhull.back(), p) >= 0) {
                uhull.pop_back();
            }
            uhull.push_back(p);

            while (sz(dhull) >= 2 && ccw(dhull[sz(dhull) - 2], dhull.back(), p) <= 0) {
                dhull.pop_back();
            }
            dhull.push_back(p);
        }

        return pair(uhull, dhull);
        // dhull.insert(dhull.end(), next(uhull.rbegin()), prev(uhull.rend()));
    }
    // use pair<T, pair<P, P>> if needed
    // (가장 짧은 거리) ** 2
    friend T closestPair(vector<P> A) {
        set<P> se;
        sort(all(A), [](P l, P r) {
            return l.y < r.y;
        });

        pair<T, pair<P, P>> ret{ (A[1] - A[0]).dist2(), {A[0], A[1]} };
        se.insert(A[0]);
        se.insert(A[1]);

        int i = 0;
        for (auto p : A) {
            P d{ 1 + sqrt(ret.first), 0 };
            while (A[i].y <= p.y - d.x) {
                se.erase(A[i++]);
            }
            auto lo = se.lower_bound(p - d), hi = se.upper_bound(p + d);
            for (; lo != hi; ++lo) {
                ret = min(ret, { (*lo - p).dist2(), {*lo, p} });
            }
            se.insert(p);
        }

        return ret.first;
    }
    // (가장 먼 거리) ** 2
    friend T rotatingCalipers(vector<P> &A) {
        auto hull = convexHull(A);
        int n = sz(hull);

        T ret = 0;
        for (int i = 0, j = 1; j < n;) {
            T mx = max(mx, (hull[j] - hull[i]).dist2());
            if (ccw(hull[i], hull[i + 1], hull[j], hull[j == n - 1 ? 0 : j + 1]) == 1) {
                ++i;
            }
            else {
                ++j;
            }
        }

        return ret;
    }
    // 시계/반시계 정렬 hull, O(n)
    friend bool pointInPolygon(vector<P> &A, P p) {
        int n = sz(A);
        int cnt = 0;

        for (int i = 0; i < n; i++) {
            // 다각형 변 위에 있는 경우
            if (ccw(p, A[i], A[i == n - 1 ? 0 : i + 1]) == 0) {
                if (min(A[i], A[i == n - 1 ? 0 : i + 1]) <= p && p <= max(A[i], A[i == n - 1 ? 0 : i + 1])) {
                    return true;
                }
            }
            else {
                // set INF
                const int INF = 1e9 + 10;
                P pp = P(INF, p.y);
                // 다각형이 꼭짓점을 지날 때 위쪽 변만 카운트
                if (segInter(A[i], A[i == n - 1 ? 0 : i + 1], p, pp) && (ccw(A[i], p, pp) == 1 || ccw(A[i == n - 1 ? 0 : i + 1], p, pp) == 1)) {
                    ++cnt;
                }
            }
        }

        return cnt & 1;
    }
    // 반시계 정렬 convex hull, O(lgn)
    friend bool pointInConvexPolygon(vector<P> &A, P p) {
        int n = sz(A);
        if (ccw(A[0], A[n - 1], p) == 1 || ccw(A[0], A[1], p) == -1) {
            return false;
        }

        int here = 0;

        for (int le = 1, ri = n - 1; le <= ri;) {
            int mid = (le + ri) / 2;
            if (ccw(A[0], A[mid], p) >= 0) {
                here = mid;
                le = mid + 1;
            }
            else {
                ri = mid - 1;
            }
        }

        if (ccw(A[0], A[here], p) == 0) {
            return min(A[0], A[here]) <= p && p <= max(A[0], A[here]);
        }

        return ccw(A[here], A[here == n - 1 ? 0 : here + 1], p) >= 0;
    }
    // 점 p에서 hull에 그은 접선
    // <최좌점 hull 인덱스, 최우점 hull 인덱스>
    friend pair<P, P> tangent(vector<P> &uhull, vector<P> &dhull, P p) {
        // auto [uhull, dhull] = convexHull2(A);

        pair<P, P> ret = pair(uhull[0], uhull[0]);
        // pi ret = pi(0, 0);

        auto f = [&](P p, P a, P b, int r) {
            int d = ccw(p, a, b);
            return d == r || (d == 0 && (a - p).dist2() > (b - p).dist2());
        };


        // int n = sz(A);

        // 최좌점
        // uhull
        int lo = 0, hi = sz(uhull) - 1;
        while (hi - lo > 3) {
            int le = (lo + lo + hi) / 3;
            int ri = (lo + hi + hi) / 3;

            if (f(p, uhull[le], uhull[ri], 1)) {
                lo = le;
            }
            else {
                hi = ri;
            }
        }

        for (int i = lo; i <= hi; i++) {
            if (f(p, ret.first, uhull[i], 1)) {
                ret.first = uhull[i];
            }
        }

        lo = 0, hi = sz(dhull) - 1;
        while (hi - lo > 3) {
            int le = (lo + lo + hi) / 3;
            int ri = (lo + hi + hi) / 3;

            if (f(p, dhull[le], dhull[ri], 1)) {
                lo = le;
            }
            else {
                hi = ri;
            }
        }

        for (int i = lo; i <= hi; i++) {
            if (f(p, ret.first, dhull[i], 1)) {
                ret.first = dhull[i];
            }
        }

        // 최우점
        lo = 0, hi = sz(uhull) - 1;
        while (hi - lo > 3) {
            int le = (lo + lo + hi) / 3;
            int ri = (lo + hi + hi) / 3;

            if (f(p, uhull[le], uhull[ri], -1)) {
                lo = le;
            }
            else {
                hi = ri;
            }
        }

        for (int i = lo; i <= hi; i++) {
            if (f(p, ret.second, uhull[i], -1)) {
                ret.second = uhull[i];
            }
        }

        lo = 0, hi = sz(dhull) - 1;
        while (hi - lo > 3) {
            int le = (lo + lo + hi) / 3;
            int ri = (lo + hi + hi) / 3;

            if (f(p, dhull[le], dhull[ri], -1)) {
                lo = le;
            }
            else {
                hi = ri;
            }
        }

        for (int i = lo; i <= hi; i++) {
            if (f(p, ret.second, dhull[i], -1)) {
                ret.second = dhull[i];
            }
        }

        return ret;
    }
};

// // O = 원점
// // 4사분면(-y축 제외) -> 1사분면 -> 2사분면 -> 3사분면
// bool cmp(P l, P r) {
//     if (O < l != O < r) {
//         return l > r;
//     }

//     if (ccw(O, l, r) != 0) {
//         return ccw(O, l, r) == 1;
//     }

//     return (l - O).dist2() < (r - O).dist2();
// }



template<typename T>
struct point3 {
    using P = point3;
    T x, y, z;
    explicit point3(T x = 0, T y = 0, T z = 0) : x(x), y(y), z(z) {}
    bool operator<(P p) const { return tuple(x, y, z) < tuple(p.x, p.y, p.z); }
    bool operator<=(P p) const { return tuple(x, y, z) <= tuple(p.x, p.y, p.z); }
    bool operator>(P p) const { return tuple(x, y, z) > tuple(p.x, p.y, p.z); }
    bool operator>=(P p) const { return tuple(x, y, z) >= tuple(p.x, p.y, p.z); }
    bool operator==(P p) const { return tuple(x, y, z) == tuple(p.x, p.y, p.z); }
    P operator+(P p) const { return P(x + p.x, y + p.y, z + p.z); }
    P operator-(P p) const { return P(x - p.x, y - p.y, z - p.z); }
    P operator*(T d) const { return P(x * d, y * d, z * d); }
    P operator/(T d) const { return P(x / d, y / d, z / d); }
    // cross product
    P operator*(P p) const { return P(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x); }
    // dot product
    T dot(P p) const { return x * p.x + y * p.y + z * p.z; }
    T dist2() const { return x * x + y * y + z * z; }
    double dist() const { return sqrt(dist2()); }
    // Azimuthal angle (longitude) to x-axis in interval [-pi, pi]
    double phi() const { return atan2(y, x); }
    // Zenith angle (latitude) to the z-axis in interval [0, pi]
    double theta() const { return atan2(sqrt(x * x + y * y), z); }
    // makes dist() = 1
    P unit() const { return *this / (T)dist(); }
    // returns unit vector normal to *this and p
    P normal(P p) const { return (*this * p).unit(); }
    // returns point rotated 'angle' radians ccw around axis
    P rotate(double angle, P axis) const {
        double s = sin(angle), c = cos(angle);
        P u = axis.unit();
        return u * dot(u) * (1 - c) + (*this) * c - (*this * u) * s;
    }
};














signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);





    using P = point<int>;

    int n; cin >> n;
    vector<P> A(n);

    for (int i = 0; i < n; i++) {
        cin >> A[i].x >> A[i].y;
    }

    int m; cin >> m;

    vector<int> imos(n + 1);

    // auto [uhull, dhull] = convexHull2(A);
//
    // debug(uhull);
    // debug(dhull);



    // int mn = min_element(all(A)) - A.begin();
    // int mx = max_element(all(A)) - A.begin();

    A = convexHull(A);

    map<P, int> inv;

    for (int i = 0; i < n; i++) {
        inv[A[i]] = i;
    }

    // auto ord = A;

    // sort(all(ord));

    assert(sz(A) == n);

    // debug(mn, mx);
    // int mx = max_element(all(A)) - A.begin();

    auto [uhull, dhull] = convexHull2(A);

    while (m--) {
        int a, b; cin >> a >> b;
        bool r = pointInConvexPolygon(A, P(a, b));
        if (r == false) {
            auto [lp, rp] = tangent(uhull, dhull, P(a, b));

            int l = inv[lp], r = inv[rp];



            debug(l, r);

            // l ~ r-1 에 1씩 더하기
            if (l < r) {
                imos[l]++;
                imos[r]--;
            }
            // l ~ n-1에 1씩 더하기
            // 0 ~ r-1에 1씩 더하기
            else {
                imos[l]++;
                imos[n]--;

                imos[0]++;
                imos[r]--;
            }
        }
        debug(imos);
    }

    debug(imos);


    int res = 0;

    for (int i = 0; i < n; i++) {
        if (i != 0) {
            imos[i] += imos[i - 1];
        }
        res += imos[i] == 0;
    }

    // using PPP = point<double>;
//
    // PPP fs = PPP(0, 0);

    cout << res << '\n';



    // sqrt

















    return 0;
}