#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using pp = pair<pii, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    vector<pp> v;
    for (int i=1; i<=m; i++) {
        int a,b; cin>>a>>b;
        if (a<b) {
            v.pb({{a,b},i});
            v.pb({{a+n,b+n},i});
        }
        else {
            v.pb({{a,b+n},i});
        }
    }
    sort(ahen(v), [](pp &lp, pp &rp) {
        return lp.fi.fi==rp.fi.fi ? lp.fi.se>rp.fi.se : lp.fi.fi<rp.fi.fi;
    });
    set<int> ers;
    int prv = 0;
    for (auto &cur : v) {
        if (cur.fi.se <= prv) {
            ers.insert(cur.se);
        }
        else prv = cur.fi.se;
    }
    for (int i=1; i<=m; i++) {
        if (ers.count(i)) continue;
        cout<<i<<' ';
    }
    cout<<'\n';
    return 0;
}