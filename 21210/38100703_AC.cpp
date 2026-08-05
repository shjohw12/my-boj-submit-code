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

    // 점 A, 직선 BC 최단거리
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

    // 점 A, 직선 BC 최단거리
    return abs((b - a) * (c - a)) / dist(b, c);
}





int par[1010];
double L[1010];
double R[1010];
double lo[1010];
double hi[1010];

int Find(int x) {
    if (par[x] == -1) {
        return x;
    }
    int p = par[x];
    par[x] = Find(p);
    return par[x];
}

void Union(int x, int y) {
    x = Find(x), y = Find(y);
    if (x != y) {
        L[y] = min(L[y], L[x]);
        R[y] = max(R[y], R[x]);
        lo[y] = min(lo[y], lo[x]);
        hi[y] = max(hi[y], hi[x]);

        par[x] = y;
    }
}



signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);





    int X, Y; cin >> X >> Y;
    int n; cin >> n;

    vector<point<double>> A(n);
    for (auto &[x, y] : A) {
        cin >> x >> y;
    }

    double le = 0, ri = X + Y;
    for (int tt = 50; tt; tt--) {
        double mid = (le + ri) / 2;

        debug(mid);

        memset(par, -1, sizeof(par));
        for (int i = 0; i < n; i++) {
            auto [x, y] = A[i];
            L[i] = x - mid;
            R[i] = x + mid;
            lo[i] = y - mid;
            hi[i] = y + mid;
        }


        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                double d = dist2(A[i], A[j]);
                if (d < 4 * mid * mid) {
                    // debug(i, j);
                    Union(i, j);
                }
            }
        }

        bool can = true;

        debug("HI");

        for (int i = 0; i < n; i++) {
            debug(par[i]);
        }

        for (int i = 0; i < n; i++) {
            // debug(i);
            int f = Find(i);
            // debug(i, f);

            debug(lo[f], hi[f], L[f], R[f]);

            if (lo[f] < 0 && hi[f] > Y) {
                can = false;
                break;
            }

            if (L[f] < 0 && R[f] > X) {
                can = false;
                break;
            }

            if (L[f] < 0 && lo[f] < 0) {
                can = false;
                break;
            }

            if (R[f] > X && hi[f] > Y) {
                can = false;
                break;
            }
        }

        if (can) {
            le = mid;
        }
        else {
            ri = mid;
        }


    }


    cout << le << '\n';




















    return 0;
}