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
using pi = pair<int,int>;
using pd = pair<double,double>;
using line = pair<pd,pd>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const double eps = 1e-9;

pd operator+(pd p1, pd p2) { return mp(p1.x+p2.x, p1.y+p2.y); }
pd operator-(pd p1, pd p2) { return mp(p1.x-p2.x, p1.y-p2.y); }
double dot(pd p1, pd p2) { return p1.x*p2.x + p1.y*p2.y; }
double det(pd p1, pd p2) { return p1.x*p2.y - p1.y*p2.x; }
// int sign(double x) { return x < -eps ? -1 : x > eps; }
// int ccw(pd a, pd b, pd c) {
	// double d = det(b-a, c-a);
	// return sign(d);
// }

double dist(pd a, pd b) {
    a.x -= b.x; a.y -= b.y;
    return sqrt(a.x*a.x + a.y*a.y);
}

int sign(double x) { return x < -eps ? -1 : x > eps; }

// ABC 예각이면 1, 직각이면 0, 둔각이면 -1
int angle(pd a, pd b, pd c) {
    double d = dot(a-b, c-b);
    return sign(d);
}

// 점 A에서 선분 BC에 내린 수선의 발까지의 거리, 수선의 발을 내릴 수 없다면 -1
double height(pd a, pd b, pd c) {
    // 각 ABC
    int a1 = angle(a, b, c);
    // 각 ACB
    int a2 = angle(a, c, b);
    if (a1>=0 && a2>=0) {
        return abs(det(b-a, c-a)) / dist(b,c);
    }
    return -1;
}

double getres(line a, line b) {
    double ret = dist(a.x, b.x);
    ret = min(ret, dist(a.x, b.y));
    ret = min(ret, dist(a.y, b.x));
    ret = min(ret, dist(a.y, b.y));
    double h = height(a.x, b.x, b.y);
    if (h>=0) ret = min(ret, h);
    h = height(a.y, b.x, b.y);
    if (h>=0) ret = min(ret, h);
    h = height(b.x, a.x, a.y);
    if (h>=0) ret = min(ret, h);
    h = height(b.y, a.x, a.y);
    if (h>=0) ret = min(ret, h);
    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    int n,m; cin>>n>>m;
    line A[2020], B[2020];
    for (int i=1; i<=n; i++) cin>>A[i].x.x>>A[i].x.y>>A[i].y.x>>A[i].y.y;
    for (int i=1; i<=m; i++) cin>>B[i].x.x>>B[i].x.y>>B[i].y.x>>B[i].y.y;
    double res = 1e18;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            res = min(res, getres(A[i], B[j]));
        }
    }
    cout<<res<<'\n';
    return 0;
}