#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1e18;

int getvalue(pii x, vector<pii> &v) {
    int idx = upper_bound(ahen(v), x) - v.begin();
    if (idx > 0) return v[idx-1].se;
    return 0;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    vector<pii> X;
    while (n--) {
        int a,b; cin>>a>>b;
        X.pb({a,b});
    }
    int m; cin>>m;
    vector<pii> Y;
    while (m--) {
        int a,b; cin>>a>>b;
        Y.pb({a,b});
    }
    for (int i=1; i<zmrl(Y); i++) {
        Y[i].se += Y[i-1].se;
    }
    int a,b; cin>>a>>b;
    int res = 0;
    for (auto &cur : X) {
        int i = cur.fi;
        res += cur.se*(getvalue({i+b, inf}, Y) - getvalue({i+a, 0}, Y));
    }
    cout << res << '\n';
    return 0;
}