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
using pp = pair<pi,int>;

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


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; pi P; cin>>n>>P.x>>P.y;
    pi A[100100];
    set<pp> se;
    for (int i=1; i<=n; i++) {
        cin>>A[i].x>>A[i].y;
        se.insert(mp(mp(A[i].x,A[i].y), i));
    }
    int res = 0;
    while (sz(se) >= 3) {
        vector<pp> uv,dv;
        for (auto &i : se) {
            while (sz(uv) >= 2 && ccw(uv[sz(uv)-2].x, uv.back().x, i.x) >= 0) uv.pop_back();
            uv.pb(i);
            while (sz(dv) >= 2 && ccw(dv[sz(dv)-2].x, dv.back().x, i.x) <= 0) dv.pop_back();
            dv.pb(i);
        }
        uv.insert(uv.end(), dv.rbegin()+1, dv.rend()-1);
        int t = 0;
        for (int i=0; i<sz(uv); i++) {
            t += ccw(P, uv[i].x, uv[i+1==sz(uv)?0:i+1].x);
        }
        if (abs(t) == sz(uv)) {
            ++res;
            for (auto &i : uv) {
                int idx = i.y;
                se.erase(mp(mp(A[idx].x, A[idx].y), idx));
            }
        }
    }
    cout<<res<<'\n';
    return 0;
}