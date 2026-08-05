#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using pi = pair<int,int>;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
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
T operator*(Point<T> l, Point<T> r) { return l.x * r.y - l.y * r.x; }

template<typename T>
T dot(Point<T> l, Point<T> r) { return l.x * r.x + l.y * r.y; }

template<typename T>
int ccw(Point<T> a, Point<T> b, Point<T> c) {
    T d = (b-a) * (c-a);
    return d < 0 ? -1 : d > 0;
    // return d < -eps ? -1 : d > eps;
}

template<typename T>
int ang(Point<T> a, Point<T> b, Point<T> c) {
    T d = dot(a-b, c-b);
    return d < 0 ? -1 : d > 0;
    // return d < -eps ? -1 : d > eps;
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



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin>>n;

    vector<Point<int>> A(n);

    for (auto &i : A) cin>>i.x>>i.y;

    vector<Point<int>> uhull,dhull;

    sort(all(A));

    for (int i=0; i<n; i++) {
        while (sz(uhull) >= 2 && ccw(uhull[sz(uhull) - 2], uhull.back(), A[i]) >= 0) uhull.pop_back();
        uhull.push_back(A[i]);
        while (sz(dhull) >= 2 && ccw(dhull[sz(dhull) - 2], dhull.back(), A[i]) <= 0) dhull.pop_back();
        dhull.push_back(A[i]);
    }

    // 회전하는 캘리퍼스
    int mx = 0;
    for (int i=0, j=sz(dhull)-1; i<sz(uhull)-1 || j>0;) {
        mx = max(mx, dist2(uhull[i], dhull[j]));
        if (i == sz(uhull)-1) --j;
        else if (j == 0) ++i;
        else if (ccw({0,0}, uhull[i+1] - uhull[i], dhull[j] - dhull[j-1]) == -1) ++i;
        else --j;
    }

    cout<<fixed<<setprecision(10);
    cout<<sqrt(mx)<<'\n';


    return 0;
}