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
int x[10005], dp[10005];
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
    dp[n] = max(abs(v[n].front()), abs(v[n].back()))*2;
    for (int i=n-1; i>=1; i--) {
        int l = max(abs(v[i].front()), abs(v[i].back()))*2;
        int idx = upper_bound(x+i, x+n+1, x[i]+l) - x;
        dp[i] = l + ((idx <= n) ? dp[idx] : 0);
        for (int j=idx; j<=n; j++) {
            dp[i] = min(dp[i], x[j]-x[i] + ((idx+1 <= n) ? dp[idx+1] : 0));
        }
    }
    printf("%d\n", dp[1]);
    return 0;
}