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
int det(pi p1, pi p2) { return p1.x*p2.y - p1.y*p2.x; }

int ccw(pi a, pi b, pi c) {
    int d = det(b-a, c-a);
    return d < 0 ? -1 : d > 0;
}

bool cross(pi a, pi b, pi c, pi d) {
    // AB를 기준으로 C,D 의 위치
    int c1 = ccw(a, b, c)*ccw(a, b, d);
    // CD를 기준으로 A,B의 위치
    int c2 = ccw(c, d, a)*ccw(c, d, b);
    // 네 점이 일직선 위에 있는 경우
    if (!c1 && !c2) {
        if (a > b) swap(a, b);
        if (c > d) swap(c, d);
        // A C B D 순서이면 교차
        return c <= b && a <= d;
    }
    // C,D가 AB를 기준으로 반대쪽에, A,B가 CD를 기준으로 반대쪽에
    return c1 <= 0 && c2 <= 0;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    pi a,b,c,d; cin>>a.x>>a.y>>b.x>>b.y>>c.x>>c.y>>d.x>>d.y;
    cout<<cross(a,b,c,d)<<'\n';
    return 0;
}