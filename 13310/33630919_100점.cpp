#include<bits/stdc++.h>
#define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int, int>;
using pd = pair<double, double>;
using line = pair<pi, pi>;
// using line = pair<pd,pd>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const double eps = 1e-9;
const double PI = acos(-1);

// homogeneous coordinate system
struct vec {
    // 점
    // c != 0 -> 점 (a/c, b/c)
    // c == 0 -> 벡터 (a, b)
    // 직선(법선벡터)
    // ax + by + c = 0
    double a, b, c;
    vec(double x, double y, double z = 1) {
        a = x; b = y; c = z;
    }

    // 정사영 (z 성분 1로)
    vec project() {
        return vec(a / c, b / c);
    }

    // 외적
    vec operator*(vec &O) {
        return vec(b * O.c - c * O.b, -(a * O.c - c * O.a), a * O.b - b * O.a);
    }

    // 두 점을 지나는 직선
    // vec l = p1*p2;

    // 두 직선의 교점
    // vec p = l1*l2;
    // if (p.c != 0) p = p.project();
};

pi operator+(pi p1, pi p2) { return mp(p1.x + p2.x, p1.y + p2.y); }
pi operator-(pi p1, pi p2) { return mp(p1.x - p2.x, p1.y - p2.y); }
int dot(pi p1, pi p2) { return p1.x * p2.x + p1.y * p2.y; }
int det(pi p1, pi p2) { return p1.x * p2.y - p1.y * p2.x; }
int ccw(pi a, pi b, pi c) {
    int d = det(b - a, c - a);
    return d < 0 ? -1 : d > 0;
}
int angle(pi a, pi b, pi c) {
    int d = dot(a - b, c - b);
    return d < 0 ? -1 : d > 0;
}
// double dist(pi a, pi b) {
//     a.x -= b.x; a.y -= b.y;
//     return sqrt(a.x*a.x + a.y*a.y);
// }
int dist(pi a, pi b) {
    a.x -= b.x; a.y -= b.y;
    return a.x * a.x + a.y * a.y;
}

// 점 A에서 선분 BC에 내린 수선의 발까지의 거리, 수선의 발을 내릴 수 없다면 -1
double height(pi a, pi b, pi c) {
    // 각 ABC
    int a1 = angle(a, b, c);
    // 각 ACB
    int a2 = angle(a, c, b);
    if (a1 >= 0 && a2 >= 0) {
        return abs(det(b - a, c - a)) / dist(b, c);
    }
    return -1;
}
// 선분 교차 판정
bool cross(pi a, pi b, pi c, pi d) {
    // AB를 기준으로 C의 위치
    int c1 = ccw(a, b, c);
    // AB를 기준으로 D의 위치
    int c2 = ccw(a, b, d);
    // CD를 기준으로 A의 위치
    int c3 = ccw(c, d, a);
    // CD를 기준으로 B의 위치
    int c4 = ccw(c, d, b);

    // 네 점이 일직선 위에 있는 경우
    if (!(c1 | c2 | c3 | c4)) {
        if (a > b) swap(a, b);
        if (c > d) swap(c, d);
        // A C B D 또는 C A D B 또는 A C D B 또는 C A B D 순서이면 교차
        return c <= b && a <= d;
    }

    // C,D가 AB를 기준으로 반대쪽에, A,B가 CD를 기준으로 반대쪽에 있으면 교차
    return c1 * c2 <= 0 && c3 * c4 <= 0;
}

pd operator+(pd p1, pd p2) { return mp(p1.x + p2.x, p1.y + p2.y); }
pd operator-(pd p1, pd p2) { return mp(p1.x - p2.x, p1.y - p2.y); }
double dot(pd p1, pd p2) { return p1.x * p2.x + p1.y * p2.y; }
double det(pd p1, pd p2) { return p1.x * p2.y - p1.y * p2.x; }
int sign(double x) { return x < -eps ? -1 : x > eps; }
int ccw(pd a, pd b, pd c) {
    double d = det(b - a, c - a);
    return sign(d);
}
int angle(pd a, pd b, pd c) {
    double d = dot(a - b, c - b);
    return sign(d);
}
double dist(pd a, pd b) {
    a.x -= b.x; a.y -= b.y;
    return sqrt(a.x * a.x + a.y * a.y);
}
// 점 A에서 선분 BC에 내린 수선의 발까지의 거리, 수선의 발을 내릴 수 없다면 -1
double height(pd a, pd b, pd c) {
    // 각 ABC
    int a1 = angle(a, b, c);
    // 각 ACB
    int a2 = angle(a, c, b);
    if (a1 >= 0 && a2 >= 0) {
        return abs(det(b - a, c - a)) / dist(b, c);
    }
    return -1;
}
// 선분 교차 판정
bool cross(pd a, pd b, pd c, pd d) {
    // AB를 기준으로 C의 위치
    int c1 = ccw(a, b, c);
    // AB를 기준으로 D의 위치
    int c2 = ccw(a, b, d);
    // CD를 기준으로 A의 위치
    int c3 = ccw(c, d, a);
    // CD를 기준으로 B의 위치
    int c4 = ccw(c, d, b);

    // 네 점이 일직선 위에 있는 경우
    if (!(c1 | c2 | c3 | c4)) {
        if (a > b) swap(a, b);
        if (c > d) swap(c, d);
        // A C B D 또는 C A D B 또는 A C D B 또는 C A B D 순서이면 교차
        return c <= b && a <= d;
    }

    // C,D가 AB를 기준으로 반대쪽에, A,B가 CD를 기준으로 반대쪽에 있으면 교차
    return c1 * c2 <= 0 && c3 * c4 <= 0;
}

int maxdist(vector<pi> &v, line *A, int n, int day) {
    for (int i = 0; i < n; i++) {
        v[i] = mp(A[i + 1].x.x + day * A[i + 1].y.x, A[i + 1].x.y + day * A[i + 1].y.y);
    }

    auto a = v;

    swap(a[0], *min_element(all(a)));
    sort(a.begin() + 1, a.end(), [&](pi l, pi r) {
        int d = ccw(a[0], l, r);
        return d ? d > 0 : l < r;
    });

    vector<pi> hull;

    for (auto i : a) {
        while (sz(hull) >= 2 && ccw(hull[sz(hull) - 2], hull.back(), i) <= 0) {
            hull.pop_back();
        }
        hull.push_back(i);
    }


    int mx = 0;

    for (int i = 0, j = 1; j < sz(hull);) {
        mx = max(mx, dist(hull[i], hull[j]));
        if (ccw(pi(0, 0), hull[i + 1] - hull[i], hull[j] - hull[j == sz(hull) - 1 ? 0 : j + 1]) == 1) {
            ++i;
        }
        else {
            ++j;
        }
    }

    return mx;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n, T; cin >> n >> T;
    line A[30030];
    for (int i = 1; i <= n; i++) cin >> A[i].x.x >> A[i].x.y >> A[i].y.x >> A[i].y.y;
    int lo = 0, hi = T;
    vector<pi> v(n);
    while (hi - lo > 3) {
        int le = (lo * 2 + hi) / 3, ri = (lo + hi * 2) / 3;
        int ledist = maxdist(v, A, n, le);
        int ridist = maxdist(v, A, n, ri);
        if (ledist > ridist) lo = le;
        else hi = ri;
    }
    int resdist = inf, resday;
    for (int i = lo; i <= hi; i++) {
        int curdist = maxdist(v, A, n, i);
        if (curdist < resdist) {
            resdist = curdist;
            resday = i;
        }
    }
    cout << resday << '\n' << resdist << '\n';
    return 0;
}