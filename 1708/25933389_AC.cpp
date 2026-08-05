#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const double eps = 1e-9;

pi operator-(pi a, pi b) {
    return mp(a.x-b.x, a.y-b.y);
}

int det(pi a, pi b) {
    return a.x*b.y - a.y*b.x;
}

int ccw(pi a, pi b, pi c) {
    int d = det(b-a, c-a);
    return d < 0 ? -1 : d > 0;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    vector<pi> v(n);
    for (auto &i : v) cin>>i.x>>i.y;
    sort(ahen(v));
    vector<pi> uv, dv;
    for (auto &i : v) {
        while (zmrl(uv) >= 2 && ccw(uv[zmrl(uv)-2], uv.back(), i) >= 0) {
            uv.pop_back();
        }
        uv.pb(i);
    }
    reverse(ahen(v));
    for (auto &i : v) {
        while (zmrl(dv) >= 2 && ccw(dv[zmrl(dv)-2], dv.back(), i) >= 0) {
            dv.pop_back();
        }
        dv.pb(i);
    }
    uv.insert(uv.end(), ahen(dv));
    sort(ahen(uv));
    uv.erase(unique(ahen(uv)), uv.end());
    cout<<zmrl(uv)<<'\n';
    return 0;
}