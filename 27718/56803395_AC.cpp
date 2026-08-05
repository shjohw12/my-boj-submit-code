#include <bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(), (x).end()
using namespace std;
using ll = long long;
constexpr int INF = 0x3f3f3f3f3f3f3f3f;
constexpr int MINF = 0xc0c0c0c0c0c0c0c0;

const double eps = 1e-9;
const double PI = M_PI;

template <typename T> inline int sgn(T x) { return x < 0 ? -1 : x > 0; }

template <typename T> struct point {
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
    // angle to x-axis in interval [-PI, PI]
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
        return os << '(' << p.x << ", " << p.y << ')';
    }
    friend T getDist2(P a, P b) { return (b - a).dist2(); }
    friend T getDist(P a, P b) { return (b - a).dist(); }
    friend T getArea(vector<P> &A) {
        int n = sz(A);
        T ret = 0;
        for (int i = 0; i < n; i++) {
            int j = i == n - 1 ? 0 : i + 1;
            ret += A[i] * A[j];
        }
        ret = abs(ret);
        return ret;
        // return ret / 2;
    }
    friend int ccw(P a, P b, P c) { return sgn((b - a) * (c - a)); }
    friend int ccw(P a, P b, P c, P d) { return ccw(P(), b - a, d - c); }
    friend int ang(P a, P b, P c) { return sgn((a - b).dot(c - b)); }
    friend double lineDist(P p, P a, P b) {
        return ((a - p) * (b - p)) / getDist(a, b);
    }
    friend double segDist(P p, P a, P b) {
        if (ang(a, b, p) == -1) {
            return getDist(p, a);
        }
        if (ang(b, a, p) == -1) {
            return getDist(p, b);
        }
        return lineDist(p, a, b);
    }
    friend int segInter(P a, P b, P c, P d) {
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
            if (b == c || a == d) {
                return 1;
            }
            return c < b && a < d ? 3 : 0;
        }
        // CD를 기준으로 A의 위치
        int c3 = ccw(c, d, a);
        // CD를 기준으로 B의 위치
        int c4 = ccw(c, d, b);

        if (c1 * c2 * c3 * c4 == 0) {
            if (c2 == 0) {
                c = d;
            } else if (c3 == 0) {
                tie(a, b, c) = tuple(c, d, a);
            } else if (c4 == 0) {
                tie(a, b, c) = tuple(c, d, b);
            }

            if (a > b) {
                swap(a, b);
            }

            return a <= c && c <= b ? 1 : 0;

        } else {
            return c1 != c2 && c3 != c4 ? 2 : 0;
        }
    }
};

void Main(int testCase) {
    int n;
    cin >> n;
    using P = point<int>;
    vector<pair<P, P>> lines(n);
    for (auto &line : lines) {
        cin >> line.first.x >> line.first.y >> line.second.x >> line.second.y;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << segInter(lines[i].first, lines[i].second, lines[j].first,
                             lines[j].second);
        }
        cout << '\n';
    }
}

signed main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);

    int TestCase = 1;
    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}