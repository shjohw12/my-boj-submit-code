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
        if (a > b) swap(a, b);
        if (c > d) swap(c, d);
        // A C B D 또는 C A D B 또는 A C D B 또는 C A B D 순서이면 교차
        return c<=b && a<=d;
    }

    // C,D가 AB를 기준으로 반대쪽에, A,B가 CD를 기준으로 반대쪽에 있으면 교차
    return c1*c2<=0 && c3*c4<=0;
}

int n;
pi A[10010];

bool pip(pi P) {
    int cnt = 0;
    for (int i=0; i<n; i++) {
        if (!ccw(P, A[i], A[i+1])) {
            if (min(A[i],A[i+1]) <= P && P <= max(A[i],A[i+1])) return true;
        }
        else {
            pi pp = mp(1e9+5, P.y);
            if (cross(A[i], A[i+1], P, pp) && ( (ccw(A[i], P, pp)) == 1 || (ccw(A[i+1], P, pp)) == 1 )) ++cnt;
        }
    }
    return cnt&1;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n;
    for (int i=0; i<n; i++) cin>>A[i].x>>A[i].y;
    A[n] = A[0];
    for (int i=0; i<3; i++) {
        pi P; cin>>P.x>>P.y;
        cout<<pip(P)<<'\n';
    }
    return 0;
}