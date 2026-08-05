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

using line = pair<pi,pi>;
pi operator+(pi p1, pi p2) { return mp(p1.x+p2.x, p1.y+p2.y); }
pi operator-(pi p1, pi p2) { return mp(p1.x-p2.x, p1.y-p2.y); }
int dot(pi p1, pi p2) { return p1.x*p2.x + p1.y*p2.y; }
int det(pi p1, pi p2) { return p1.x*p2.y - p1.y*p2.x; }
int ccw(pi a, pi b, pi c) {
    int d = det(b-a, c-a);
    return d < 0 ? -1 : d > 0;
}
int angle(pi a, pi b, pi c) {
    int d = dot(a-b, c-b);
    return d < 0 ? -1 : d > 0;
}
double dist(pi a, pi b) {
    a.x -= b.x; a.y -= b.y;
    return sqrt(a.x*a.x + a.y*a.y);
}
// 점 A에서 선분 BC에 내린 수선의 발까지의 거리, 수선의 발을 내릴 수 없다면 -1
double height(pi a, pi b, pi c) {
    // 각 ABC
    int a1 = angle(a, b, c);
    // 각 ACB
    int a2 = angle(a, c, b);
    if (a1>=0 && a2>=0) {
        return abs(det(b-a, c-a)) / dist(b,c);
    }
    return -1;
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
        // A C B D 또는 C A D B 순서이면 교차
        return c<=b && a<=d;
    }

    // C,D가 AB를 기준으로 반대쪽에, A,B가 CD를 기준으로 반대쪽에 있으면 교차
    return c1*c2<=0 && c3*c4<=0;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    pi robot[15], house[15];
    for (int i=0; i<n; i++) cin>>robot[i].x>>robot[i].y;
    for (int i=0; i<n; i++) cin>>house[i].x>>house[i].y;
    vector<int> v(n);
    for (int i=0; i<n; i++) {
        v[i] = i;
    }
    do {
        vector<line> u;
        for (int i=0; i<n; i++) {
            u.pb(mp(robot[i], house[v[i]]));
        }
        bool yes = true;
        for (int i=0; i<n-1; i++) {
            for (int j=i+1; j<n; j++) {
                if (cross(u[i].x, u[i].y, u[j].x, u[j].y)) {
                    yes = false;
                    break;
                }
            }
            if (!yes) break;
        }
        if (yes) {
            for (int i=0; i<n; i++) cout<<v[i]+1<<'\n';
            return 0;
        }
    } while (next_permutation(all(v)));
    return 0;
}