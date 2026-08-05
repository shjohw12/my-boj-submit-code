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
    for (auto &[x,y] : v) cin>>x>>y;
    sort(all(v));
    memset(dp, -1, sizeof(dp));

    function<int(int,int)> go = [&](int cur, int prv) {
        if (~dp[cur][prv]) return dp[cur][prv];
        int &ret = dp[cur][prv];
        if (cur > prv) {
            if (cur == n-1) return v[cur].second;
            ret = go(cur+1, prv);
            int nxt = lower_bound(all(v), pi(2*v[cur].first - v[prv].first, minf)) - v.begin();
            ret = max(ret, v[cur].second + (nxt < n ? go(nxt, cur) : 0));
        }
        else {
            if (cur == 0) return v[cur].second;
            ret = go(cur-1, prv);
            int nxt = upper_bound(all(v), pi(2*v[cur].first - v[prv].first, inf)) - v.begin() - 1;
            ret = max(ret, v[cur].second + (nxt >= 0 ? go(nxt, cur) : 0));
        }
        return ret;
    };

    int res = 0;

    for (int i=0; i<n; i++) {
        if (i < n-1) res = max(res, go(i+1, i) + v[i].second);
        if (i > 0) res = max(res, go(i-1, i) + v[i].second);
    }

    cout<<res<<'\n';

    return 0;
}