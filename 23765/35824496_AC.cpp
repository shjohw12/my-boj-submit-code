#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



using ld = long double;
#define double ld
#define x first
#define y second
const double eps = 1e-12;
const double PI = M_PI;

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














int S[405][405];
int dp[405][15];


signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);





    int n, K; cin >> n >> K;
    vector<pi> A(n), hull;

    for (auto &i : A) {
        cin >> i.x >> i.y;
        i.x *= 2, i.y *= 2;
    }

    swap(A[0], *min_element(all(A)));
    sort(A.begin() + 1, A.end(), [&](pi l, pi r) {
        int d = ccw(A[0], l, r);
        return d ? d == 1 : l < r;
    });

    for (auto i : A) {
        while (sz(hull) >= 2 && ccw(hull[sz(hull) - 2], hull.back(), i) <= 0) {
            hull.pop_back();
        }
        hull.push_back(i);
    }

    n = sz(hull);

    assert(n >= 3);

    for (int l = 2; l < n; l++) {
        for (int i = 0; i < n; i++) {
            int j = (i + l) % n;
            int jj = (i + l - 1) % n;

            S[i][j] = S[i][jj] + abs((hull[j] - hull[i]) * (hull[jj] - hull[i])) / 2;
        }
    }

    int area = S[0][n - 1];

    if (K >= n) {
        int res = area;
        res /= 2;
        cout << res / 2;
        if (res & 1) {
            cout << ".5";
        }
        else {
            cout << ".0";
        }
        cout << '\n';
        return 0;
    }

    int res = 0;

    for (int x = 0; x < n; x++) {
        memset(dp, 0x3f, sizeof(dp));
        dp[x][0] = 0;

        for (int i = x + 1, t = 1; t < n; i++, t++) {
            if (i == n) {
                i = 0;
            }
            for (int j = x, tt = 0; tt < t; j++, tt++) {
                if (j == n) {
                    j = 0;
                }
                for (int k = 1; k <= min(K - 1, t); k++) {
                    dp[i][k] = min(dp[i][k], dp[j][k - 1] + S[j][i]);
                }
            }
        }

        int mn = inf;

        for (int i = x + 1, t = 1; t < n; i++, t++) {
            if (i == n) {
                i = 0;
            }
            mn = min(mn, dp[i][K - 1] + S[i][x]);
        }


        res = max(res, area - mn);
    }

    res /= 2;
    cout << res / 2;
    if (res & 1) {
        cout << ".5";
    }
    else {
        cout << ".0";
    }
    cout << '\n';













    return 0;
}