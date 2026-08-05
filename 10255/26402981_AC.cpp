#include<bits/stdc++.h>
#define int long long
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

pi operator+(pi p1, pi p2) { return mp(p1.x+p2.x, p1.y+p2.y); }
pi operator-(pi p1, pi p2) { return mp(p1.x-p2.x, p1.y-p2.y); }
int dot(pi p1, pi p2) { return p1.x*p2.x + p1.y*p2.y; }
int det(pi p1, pi p2) { return p1.x*p2.y - p1.y*p2.x; }
int ccw(pi a, pi b, pi c) {
    int d = det(b-a, c-a);
    return d < 0 ? -1 : d > 0;
}

// 선분 교차 판정
int cross(pi a, pi b, pi c, pi d) {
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
        if (b==c || a==d) {
            return 1;
        }
        // printf("%lld %lld %lld %lld %lld %lld %lld %lld\n", a.x,a.y,b.x,b.y,c.x,c.y,d.x,d.y);
        return 100;
    }

    // C,D가 AB를 기준으로 반대쪽에, A,B가 CD를 기준으로 반대쪽에 있으면 교차
    c1=c1*c2;
    c2=c3*c4;
    if (c1<=0 && c2<=0) {
        return 1;
    }
    return 0;
}

// 선분 AB위에 C가 있는지 판별
bool cross2(pi a, pi b, pi c) {
    int cc = ccw(a,b,c);
    if (cc) return 0;
    if (a==c || b==c) return 1;
    pi A[3] = {a,b,c};
    sort(A, A+3);
    if (A[1] == c) return 1;
    return 0;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int xmn,ymn,xmx,ymx; cin>>xmn>>ymn>>xmx>>ymx;
        pi A = mp(xmn, ymn);
        pi B = mp(xmn, ymx);
        pi C = mp(xmx, ymx);
        pi D = mp(xmx, ymn);
        int x1,y1,x2,y2; cin>>x1>>y1>>x2>>y2;
        pi P = mp(x1, y1);
        pi Q = mp(x2, y2);
        int cnt = 0;
        cnt += cross(A, B, P, Q);
        // printf("%lld\n", cnt);
        cnt += cross(B, C, P, Q);
        // printf("%lld\n", cnt);
        cnt += cross(C, D, P, Q);
        // printf("%lld\n", cnt);
        cnt += cross(D, A, P, Q);
        // printf("%lld\n", cnt);
        if (cnt<=1) {
            cout<<cnt<<'\n';
            continue;
        }
        if (cnt>=100) {
            cout<<4<<'\n';
            continue;
        }
        cnt -= cross2(P, Q, A);
        cnt -= cross2(P, Q, B);
        cnt -= cross2(P, Q, C);
        cnt -= cross2(P, Q, D);
        cout<<cnt<<'\n';
    }
    return 0;
}