#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int dp[1010][1010];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<pi> v(n);
    for (auto &[x,y] : v) {
        cin>>x>>y;
    }

    function<int(int,int)> go = [&](int cur, int prv) {
        if (~dp[cur][prv+1]) return dp[cur][prv+1];
        int &ret = dp[cur][prv+1];
        ret = v[cur].second;
        int nxt;
        if (prv == -1) nxt = cur + 1;
        else {
            int d = v[cur].first - v[prv].first;
            assert(d > 0);
            nxt = lower_bound(all(v), pi(v[cur].first + d, minf)) - v.begin();
        }
        int mx = 0;
        for (int i=nxt; i<n; i++) {
            mx = max(mx, go(i, cur));
        }
        return ret + mx;
    };

    int res = 0;

    for (int tt=2; tt; tt--) {
        memset(dp, -1, sizeof(dp));
        for (auto &[x,_] : v) x = -x;
        sort(all(v));
        for (int i=0; i<n; i++) {
            res = max(res, go(i, -1));
        }
    }

    cout<<res<<'\n';

    return 0;
}