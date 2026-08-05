#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
using pd = pair<double,double>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const double eps = 1e-9;

pi operator+(pi p1, pi p2) { return pi(p1.x+p2.x, p1.y+p2.y); }
pi operator-(pi p1, pi p2) { return pi(p1.x-p2.x, p1.y-p2.y); }
pd operator+(pd p1, pd p2) { return pd(p1.x+p2.x, p1.y+p2.y); }
pd operator-(pd p1, pd p2) { return pd(p1.x-p2.x, p1.y-p2.y); }
int dot(pi p1, pi p2) { return p1.x*p2.x + p1.y*p2.y; }
int det(pi p1, pi p2) { return p1.x*p2.y - p1.y*p2.x; }
double dot(pd p1, pd p2) { return p1.x*p2.x + p1.y*p2.y; }
double det(pd p1, pd p2) { return p1.x*p2.y - p1.y*p2.x; }
int sign(double x) { return x < -eps ? -1 : x > eps; }
int ccw(pi a, pi b, pi c) {
    int d = det(b-a, c-a);
    return d < 0 ? -1 : d > 0;
}
int ccw(pd a, pd b, pd c) {
	double d = det(b-a, c-a);
	return sign(d);
}
int angle(pi a, pi b, pi c) {
    int d = dot(a-b, c-b);
    return d < 0 ? -1 : d > 0;
}
int angle(pd a, pd b, pd c) {
    double d = dot(a-b, c-b);
    return sign(d);
}
int dist2(pi a, pi b) {
    return dot(a-b, a-b);
}
double dist2(pd a, pd b) {
    return dot(a-b, a-b);
}
// 점 A에서 선분 BC로의 최단 거리
double height(pi a, pi b, pi c) {
    if (angle(a,b,c) == -1) {
        return sqrt(dist2(a,b));
    }
    if (angle(a,c,b) == -1) {
        return sqrt(dist2(a,c));
    }
    return abs(det(b-a, c-a)) / sqrt(dist2(b,c));
}
// 점 A에서 선분 BC로의 최단 거리
double height(pd a, pd b, pd c) {
    if (angle(a,b,c) == -1) {
        return sqrt(dist2(a,b));
    }
    if (angle(a,c,b) == -1) {
        return sqrt(dist2(a,c));
    }
    return abs(det(b-a, c-a)) / sqrt(dist2(b,c));
}
// 선분 교차 판정
bool cross(pi a, pi b, pi c, pi d) {
    // AB를 기준으로 C의 위치
    int c1 = ccw(a,b,c);
    // AB를 기준으로 D의 위치
    int c2 = ccw(a,b,d);
    // CD를 기준으로 A의 위치
    int c3 = ccw(c,d,a);
    // CD를 기준으로 B의 위치
    int c4 = ccw(c,d,b);

    // 네 점이 일직선 위에 있는 경우
    if (!(c1|c2|c3|c4)) {
        if (a > b) swap(a,b);
        if (c > d) swap(c,d);
        // A C B D 또는 C A D B 또는 A C D B 또는 C A B D 순서이면 교차
        return c<=b && a<=d;
    }

    // C,D가 AB를 기준으로 반대쪽에, A,B가 CD를 기준으로 반대쪽에 있으면 교차
    return c1*c2<=0 && c3*c4<=0;
}
// 선분 교차 판정
bool cross(pd a, pd b, pd c, pd d) {
    // AB를 기준으로 C의 위치
    int c1 = ccw(a,b,c);
    // AB를 기준으로 D의 위치
    int c2 = ccw(a,b,d);
    // CD를 기준으로 A의 위치
    int c3 = ccw(c,d,a);
    // CD를 기준으로 B의 위치
    int c4 = ccw(c,d,b);

    // 네 점이 일직선 위에 있는 경우
    if (!(c1|c2|c3|c4)) {
        if (a > b) swap(a,b);
        if (c > d) swap(c,d);
        // A C B D 또는 C A D B 또는 A C D B 또는 C A B D 순서이면 교차
        return c<=b && a<=d;
    }

    // C,D가 AB를 기준으로 반대쪽에, A,B가 CD를 기준으로 반대쪽에 있으면 교차
    return c1*c2<=0 && c3*c4<=0;
}

using line = pair<pi,pi>;

int root[3030];
int zmrl[3030];
line L[3030];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    iota(root+1, root+n+1, 1);
    fill(zmrl+1, zmrl+n+1, 1);
    for (int i=1; i<=n; i++) {
        cin>>L[i].x.x>>L[i].x.y>>L[i].y.x>>L[i].y.y;
    }

    function<int(int)> Find = [&](int x) {
        return root[x] == x ? x : root[x] = Find(root[x]);
    };

    auto Union = [&](int x, int y) {
        x = Find(x), y = Find(y);
        if (x == y) return;
        root[x] = y;
        zmrl[y] += zmrl[x];
    };

    for (int i=1; i<=n; i++) {
        for (int j=i+1; j<=n; j++) {
            if (cross(L[i].x, L[i].y, L[j].x, L[j].y)) {
                Union(i, j);
            }
        }
    }

    int cnt = 0, mx = 0;
    vector<bool> chk(n+5, 0);
    for (int i=1; i<=n; i++) {
        int f = Find(i);
        if (chk[f]) continue;
        chk[f] = 1;
        ++cnt;
        mx = max(mx, zmrl[f]);
    }

    cout<<cnt<<'\n'<<mx<<'\n';

    return 0;
}