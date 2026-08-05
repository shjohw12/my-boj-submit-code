#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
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
    os << ']';
    return os;
}

template<typename T1, typename T2>
ostream &operator<<(ostream &os, pair<T1, T2> p) {
    os << '(' << p.first << ' ' << p.second << ')';
    return os;
}
void debug_out(auto a) {
    cerr << a << endl;
}
void debug_out(auto a, auto b) {
    bool flag = false;
    cerr << '[';
    while (a != b) {
        if (flag) {
            cerr << ' ';
        }
        flag = true;
        cerr << *a++;
    }
    cerr << ']' << endl;
}
#define debug(...) cerr << #__VA_ARGS__ << " = ", debug_out(__VA_ARGS__)
#else
#define debug(...) 0xF
#endif










using ld = long double;
#define double ld
#define x first
#define y second
const ld eps = 1e-14L;
const ld PI = M_PI;

template<typename T>
using point = pair<T, T>;

template<typename T>
point<T> operator+(point<T> l, point<T> r) { return pair(l.x + r.x, l.y + r.y); }

template<typename T>
void operator+=(point<T> &l, point<T> r) { l.x += r.x, l.y += r.y; }

template<typename T>
point<T> operator-(point<T> l, point<T> r) { return pair(l.x - r.x, l.y - r.y); }

template<typename T>
void operator-=(point<T> &l, point<T> r) { l.x -= r.x, l.y -= r.y; }

template<typename T>
point<T> operator*(point<T> l, T r) { return pair(l.x * r, l.y * r); }

template<typename T>
void operator*=(point<T> &l, T r) { l.x *= r, l.y *= r; }

template<typename T>
T operator*(point<T> l, point<T> r) { return l.x * r.y - l.y * r.x; }

template<typename T>
T dot(point<T> l, point<T> r) { return l.x * r.x + l.y * r.y; }

template<typename T>
int ccw(point<T> a, point<T> b, point<T> c) {
    T d = (b - a) * (c - a);
    return d < 0 ? -1 : d > 0;
}

template<typename T>
int ang(point<T> a, point<T> b, point<T> c) {
    T d = dot(a - b, c - b);
    return d < 0 ? -1 : d > 0;
}

template<typename T>
T dist2(point<T> a, point<T> b) {
    a -= b;
    return dot(a, a);
}

template<typename T>
ld dist(point<T> a, point<T> b) {
    return sqrtl(dist2(a, b));
}

// 점 A, 선분 BC 최단거리
template<typename T>
ld line_dist(point<T> a, point<T> b, point<T> c) {
    if (ang(a, b, c) == -1) {
        return dist(a, b);
    }
    if (ang(a, c, b) == -1) {
        return dist(a, c);
    }
    return abs((b - a) * (c - a)) / dist(b, c);
}

template<typename T>
bool intersect(point<T> a, point<T> b, point<T> c, point<T> d) {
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

// 2차원 점 (a, b)
// (a, b, 1)

// 2차원 직선 ax + by + c = 0
// (a, b, c)

// 두 점을 지나는 직선
// l = p1 * p2

// 두 직선의 교점
// p = l1 * l2

template<typename T>
using point3 = pair<pair<T, T>, T>;

template<typename T>
point3<T> operator+(point3<T> l, point3<T> r) { return pair(pair(l.x.x + r.x.x, l.x.y + r.x.y), l.y + r.y); }

template<typename T>
void operator+=(point3<T> &l, point3<T> r) { l.x.x += r.x.x, l.x.y += r.x.y, l.y += r.y; }

template<typename T>
point3<T> operator-(point3<T> l, point3<T> r) { return pair(pair(l.x.x - r.x.x, l.x.y - r.x.y), l.y - r.y); }

template<typename T>
void operator-=(point3<T> &l, point3<T> r) { l.x.x -= r.x.x, l.x.y -= r.x.y, l.y -= r.y; }

template<typename T>
point3<T> operator*(point3<T> l, T r) { return pair(pair(l.x.x * r, l.x.y * r), l.y * r); }

template<typename T>
void operator*=(point3<T> &l, T r) { l.x.x *= r, l.x.y *= r, l.y *= r; }

template<typename T>
point3<T> operator*(point3<T> l, point3<T> r) {
    return pair(pair(l.x.y * r.y - l.y * r.x.y, -l.x.x * r.y + l.y * r.x.x), l.x.x * r.x.y - l.x.y * r.x.x);
}

template<typename T>
T dot(point3<T> l, point3<T> r) { return l.x.x * r.x.x + l.x.y * r.x.y + l.y * r.y; }

template<typename T>
T dist2(point3<T> a, point3<T> b) {
    a -= b;
    return dot(a, a);
}

template<typename T>
ld dist(point3<T> a, point3<T> b) {
    return sqrtl(dist2(a, b));
}

// 점 A, 선분 BC 최단거리
template<typename T>
ld line_dist(point3<T> a, point3<T> b, point3<T> c) {
    if (ang(a, b, c) == -1) {
        return dist(a, b);
    }
    if (ang(a, c, b) == -1) {
        return dist(a, c);
    }
    return abs((b - a) * (c - a)) / dist(b, c);
}







signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);


    int n, R, bx, by, bvx, bvy; cin >> n >> R >> bx >> by >> bvx >> bvy;

    vector<pair<double, double>> v;
    vector<double> zip;

    int cnt = 0;

    using p3 = point3<int>;

    for (int i = 0; i < n; i++) {
        int x, y, vx, vy; cin >> x >> y >> vx >> vy;
        x -= bx, y -= by;
        vx -= bvx, vy -= bvy;
        debug(x);
        debug(y);
        debug(vx);
        debug(vy);
        if (vx == 0 && vy == 0) {
            if (dist2(pi(0, 0), pi(x, y)) <= R * R) {
                ++cnt;
            }
        }
        else {
            p3 p = p3(pair(x, y), 1);
            p3 q = p3(pair(x + vx, x + vy), 1);

            p3 l1 = p * q;
            p3 l2 = p3(pair(-l1.x.y, l1.x.x), 0);

            p3 r = l1 * l2;

            double cx = r.x.x / double(r.y), cy = r.x.y / double(r.y);

            double h = hypot(cx, cy);


            if (h < R) {
                double t = hypot(cx - x, cy - y) / sqrtl(vx * vx + vy * vy);

                double theta = asin(h / R);

                double len = cos(theta) * (R + 0.0001);

                double tt = len / sqrtl(vx * vx + vy * vy);


                debug(t - tt);
                debug(t + tt);
                zip.push_back(t - tt);
                zip.push_back(t + tt);
                v.emplace_back(t - tt, t + tt);
            }
        }
    }

    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());

    vector<int> imos(sz(zip));

    for (auto [L, R] : v) {
        int lidx = lower_bound(all(zip), L) - zip.begin();
        int ridx = lower_bound(all(zip), R) - zip.begin();

        ++imos[lidx];
        if (ridx + 1 != sz(zip)) {
            --imos[ridx];
        }
    }

    for (int i = 1; i < sz(imos); i++) {
        imos[i] += imos[i - 1];
    }


    cout << *max_element(all(imos)) + cnt << '\n';




























    return 0;
}