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

int dist(pi a, pi b) {
    a.x -= b.x; a.y -= b.y;
    return a.x*a.x + a.y*a.y;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int TC; cin>>TC;
    pi A[200200];
    for (int tc=1; tc<=TC; tc++) {
        int n; cin>>n;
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
        // uv.insert(uv.end(), dv.rbegin()+1, dv.rend()-1);
        // 회전하는 캘리퍼스(모노톤 체인)
        int mxd = 0;
        pi mxp[2];
        for (int i=0, j=sz(dv)-1; i<sz(uv)-1 || j>0; ) {
            int d = dist(uv[i], dv[j]);
            if (d > mxd) {
                mxd = d;
                mxp[0] = uv[i], mxp[1] = dv[j];
            }
            if (i+1 == sz(uv)) --j;
            else if (!j) ++i;
            else if (ccw(mp(0,0), uv[i+1]-uv[i], dv[j]-dv[j-1]) == -1) ++i;
            else --j;
        }
        cout<<mxp[0].x<<' '<<mxp[0].y<<' '<<mxp[1].x<<' '<<mxp[1].y<<'\n';
    }
    return 0;
}