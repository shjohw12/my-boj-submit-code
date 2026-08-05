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

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const double eps = 1e-9;
const pi P = mp(1e18, 1e18);

// homogeneous coordinate system
struct vec {
    // 점
    // c != 0 -> 점 (a/c, b/c)
    // c == 0 -> 벡터 (a, b)
    // 직선(법선벡터)
    // ax + by + c = 0
    double a,b,c;
    vec(double x, double y, double z=1) {
        a=x; b=y; c=z;
    }

    // 정사영 (z 성분 1로)
    vec project() { return vec(a/c, b/c); }

    // 외적
    vec operator*(vec &O) {
        return vec(b*O.c - c*O.b, -(a*O.c - c*O.a), a*O.b - b*O.a);
    }

    // 두 점을 지나는 직선
    // vec l = p1*p2;

    // 두 직선의 교점
    // vec p = l1*l2;
    // if (p.c != 0) p = p.project();
};

pi operator+(pi p1, pi p2) { return mp(p1.x+p2.x, p1.y+p2.y); }
pi operator-(pi p1, pi p2) { return mp(p1.x-p2.x, p1.y-p2.y); }
int dot(pi p1, pi p2) { return p1.x*p2.x + p1.y*p2.y; }
int det(pi p1, pi p2) { return p1.x*p2.y - p1.y*p2.x; }
int ccw(pi a, pi b, pi c) {
    int d = det(b-a, c-a);
    return d < 0 ? -1 : d > 0;
}

// 선분 교차 판정
int cross(pi a, pi b, pi c, pi d, pi &ans) {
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
        if (a > b) swap(a, b);
        if (c > d) swap(c, d);
        // A C B D 순서이면 교차
        if (c>b || a>d) {
            return 0;
        }
        if (b==c) {
            ans = b;
            return 1;
        }
        if (a==d) {
            ans = a;
            return 1;
        }
        return 2;
    }

    // C,D가 AB를 기준으로 반대쪽에, A,B가 CD를 기준으로 반대쪽에 있으면 교차
    c1=c1*c2;
    c2=c3*c4;
    if (c1<=0 && c2<=0) {
        return 1;
    }
    return 0;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    pi a,b,c,d; cin>>a.x>>a.y>>b.x>>b.y>>c.x>>c.y>>d.x>>d.y;
    pi ans = P;
    int res = cross(a,b,c,d,ans);
    if (res!=1) {
        cout<<(res==2)<<'\n';
        return 0;
    }
    cout<<1<<'\n';
    if (ans != P) {
        cout<<ans.x<<' '<<ans.y<<'\n';
        return 0;
    }
    vec A = vec(a.x, a.y);
    vec B = vec(b.x, b.y);
    vec C = vec(c.x, c.y);
    vec D = vec(d.x, d.y);
    vec l1 = A*B; vec l2 = C*D;
    vec p = l1*l2;
    if (p.c != 0) p = p.project();
    cout<<p.a<<' '<<p.b<<'\n';
    return 0;
}