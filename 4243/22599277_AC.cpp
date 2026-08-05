#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using pp = pair<pii, bool>;
const int inf = 1e18;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n,a; cin>>n>>a;
        int dist[105], psum[105], dp[105][105][2];
        for (int i=1; i<n; i++) cin>>dist[i];
        psum[1] = 0;
        for (int i=2; i<=n; i++) psum[i] = psum[i-1] + dist[i-1];
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) {
                dp[i][j][0] = dp[i][j][1] = inf;
            }
        }
        dp[a][a][0] = dp[a][a][1] = 0;
        queue<pp> q;
        q.push({{a, a}, false});
        q.push({{a, a}, true});
        while (zmrl(q)) {
            pp cur = q.front(); q.pop();
            int le = cur.fi.fi, ri = cur.fi.se;
            if (le == 1 && ri == n) continue;
            if (le == 1) {
                int sum = psum[ri]*(n-ri);
                for (int i=ri; i<n; i++) {
                    sum += dist[i]*(n-i);
                }
                if (dp[1][n][!cur.se] > dp[le][ri][cur.se] + sum) {
                    dp[1][n][!cur.se] = dp[le][ri][cur.se] + sum;
                }
                continue;
            }
            if (ri == n) {
                int sum = (psum[n]-psum[le])*(le-1);
                for (int i=le-1; i>=1; i--) {
                    sum += dist[i]*i;
                }
                if (dp[1][n][!cur.se] > dp[le][ri][cur.se] + sum) {
                    dp[1][n][!cur.se] = dp[le][ri][cur.se] + sum;
                }
                continue;
            }
            if (!cur.se) {
                int sum = (psum[ri]-psum[le])*(le-1+n-ri);
                for (int i=ri; i<n; i++) {
                    sum += dist[i]*(le-1+n-i);
                    if (dp[le][i+1][!cur.se] > dp[le][ri][cur.se] + sum) {
                        dp[le][i+1][!cur.se] = dp[le][ri][cur.se] + sum;
                        q.push({{le, i+1}, !cur.se});
                    }
                }
            }
            else {
                int sum = (psum[ri]-psum[le])*(le-1+n-ri);
                for (int i=le-1; i>=1; i--) {
                    sum += dist[i]*(i+n-ri);
                    if (dp[i][ri][!cur.se] > dp[le][ri][cur.se] + sum) {
                        dp[i][ri][!cur.se] = dp[le][ri][cur.se] + sum;
                        q.push({{i, ri}, !cur.se});
                    }
                }
            }
        }
        cout << min(dp[1][n][0], dp[1][n][1]) << '\n';
    }
    return 0;
}