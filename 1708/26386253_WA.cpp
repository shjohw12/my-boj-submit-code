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


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    pi A[100100];
    for (int i=1; i<=n; i++) cin>>A[i].x>>A[i].y;
    sort(A+1, A+n+1);
    sort(A+2, A+n+1, [&](pi &p1, pi &p2) {
        // int d = det(p1-A[1], p2-A[1]);
        // return d ? d > 0 : p1.x < p2.x;
        return (p1.x-A[1].x)*(p2.y-A[1].y) > (p1.y-A[1].y)*(p2.x-A[1].x);
    });
    vector<pi> v;
    v.pb(A[1]); v.pb(A[2]);
    for (int i=3; i<=n; i++) {
        while (sz(v) >= 2 && ccw(v[sz(v)-2], v.back(), A[i]) <= 0) v.pop_back();
        v.pb(A[i]);
    }
    cout<<sz(v)<<'\n';
    return 0;
}