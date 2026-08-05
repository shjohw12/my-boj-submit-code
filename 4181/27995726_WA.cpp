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

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<pi> v;
    for (int i=1; i<=n; i++) {
        int a,b; char c; cin>>a>>b>>c;
        if (c == 'N') continue;
        v.pb(pi(a,b));
    }
    sort(all(v));
    sort(v.begin()+1, v.end(), [&](pi &p1, pi &p2) {
        int d = det(p1-v[0], p2-v[0]);
        return d ? d > 0 : (p1.y >= v[0].y || p1.x == v[0].x ? p1 < p2 : p1 > p2);
    });

    cout<<sz(v)<<'\n';
    for (auto &[a,b] : v) cout<<a<<' '<<b<<'\n';

    return 0;
}