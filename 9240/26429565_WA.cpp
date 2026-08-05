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

double dist(pi a, pi b) {
    a.x -= b.x; a.y -= b.y;
    return sqrt(a.x*a.x + a.y*a.y);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    int n; cin>>n;
    pi A[100100];
    for (int i=1; i<=n; i++) cin>>A[i].x>>A[i].y;
    sort(A+1, A+n+1);
    vector<pi> uv,dv;
    uv.pb(A[1]); uv.pb(A[2]);
    dv.pb(A[1]); dv.pb(A[2]);
    for (int i=3; i<=n; i++) {
        while (sz(uv) >= 2 && ccw(uv[sz(uv)-2], uv.back(), A[i]) >= 0) uv.pop_back();
        uv.pb(A[i]);
        while (sz(dv) >= 2 && ccw(dv[sz(dv)-2], dv.back(), A[i]) <= 0) dv.pop_back();
        dv.pb(A[i]);
    }
    uv.insert(uv.end(), dv.rbegin()+1, dv.rend()-1);
    int p=0, q=1;
    double res = 0;
    int sz = sz(uv);
    while (sz--) {
        res = max(res, dist(uv[p], uv[q]));
        pi a = uv[p], b = uv[p+1==sz?0:p+1], c = uv[q], d = uv[q+1==sz?0:q+1];
        int cc = ccw(mp(0,0), b-a, c-d);
        if (cc>=0) {
            if (++p==sz) p=0;
        }
        else {
            if (++q==sz) q=0;
        }
    }
    cout<<res<<'\n';
    return 0;
}