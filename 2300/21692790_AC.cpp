#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;

vector <pii> tmp;
vector <int> v[10005];
int x[10005], len[10005], dp[10005];
int main() {
    int n; scanf("%d", &n);
    while (n--) {
        int x,y; scanf("%d%d",&x,&y);
        tmp.pb({x, y});
    }
    sort(tmp.begin(), tmp.end());
    int prev = x[1] = tmp[0].fi, idx = 1;
    for (pii p : tmp) {
        if (p.fi > prev) {
            v[++idx].pb(p.se);
            x[idx] = prev = p.fi;
        }
        else {
            v[idx].pb(p.se);
        }
    }
    n = idx;
    for (int i=1; i<=n; i++) len[i] = max(abs(v[i][0]), abs(v[i].back()))*2;
    for (int i=n; i>=1; i--) {
        dp[i] = len[i] + dp[i+1];
        int mmax = len[i];
        for (int j=i+1; j<=n; j++) {
            mmax = max(mmax, len[j]);
            dp[i] = min(dp[i], max(mmax, x[j]-x[i]) + dp[j+1]);
        }
    }
    printf("%d\n", dp[1]);
    return 0;
}