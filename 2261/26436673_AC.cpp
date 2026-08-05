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

int dist(pi a, pi b) {
    a.x-=b.x; a.y-=b.y;
    return a.x*a.x + a.y*a.y;
}

struct _cmp {
    bool operator()(const pi &p1, const pi &p2) const {
        return p1.y != p2.y ? p1.y < p2.y : p1.x < p2.x;
    }
};

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    pi A[100100];
    for (int i=1; i<=n; i++) cin>>A[i].x>>A[i].y;
    sort(A+1, A+n+1);
    int res = dist(A[1], A[2]);
    set<pi, _cmp> se;
    se.insert(A[1]); se.insert(A[2]);
    int idx = 0;
    for (int i=3; i<=n; i++) {
        pi cur = A[i];
        while (idx < i) {
            int x = cur.x - A[idx].x;
            if (x*x < res) break;
            se.erase(A[idx++]);
        }
        int d = sqrt(res) + 1;
        auto lo = se.lower_bound(mp(minf, cur.y-d));
        auto hi = se.upper_bound(mp(inf, cur.y+d));
        for (auto it = lo; it != hi; ++it) {
            res = min(res, dist(cur, *it));
        }
        se.insert(cur);
    }
    cout<<res<<'\n';
    return 0;
}