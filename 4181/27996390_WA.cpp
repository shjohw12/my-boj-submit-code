#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

pi operator+(pi p1, pi p2) { return pi(p1.x+p2.x, p1.y+p2.y); }
pi operator-(pi p1, pi p2) { return pi(p1.x-p2.x, p1.y-p2.y); }
int dot(pi p1, pi p2) { return p1.x*p2.x + p1.y*p2.y; }
int det(pi p1, pi p2) { return p1.x*p2.y - p1.y*p2.x; }
int ccw(pi a, pi b, pi c) {
    int d = det(b-a, c-a);
    return d < 0 ? -1 : d > 0;
}


pi ust[100100];
pi dst[100100];
int utop=-1;
int dtop=-1;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<pi> v;
    for (int i=1; i<=n; i++) {
        int a,b; char c; cin>>a>>b>>c;
        if (c == 'Y') {
            v.pb(pi(a,b));
        }
    }

    sort(all(v));
    for (auto &i : v) {
        while (utop>0 && ccw(ust[utop-1], ust[utop], i) > 0) --utop;
        ust[++utop] = i;
        while (dtop>0 && ccw(dst[dtop-1], dst[dtop], i) < 0) --dtop;
        dst[++dtop] = i;
    }
    for (int i=dtop-1; i; i--) {
        ust[++utop] = dst[i];
    }

    cout<<utop+1<<'\n';
    for (int i=0; i<=utop; i++) cout<<ust[i].x<<' '<<ust[i].y<<'\n';

    return 0;
}