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
    for (int i=1; i<=n; i++) len[i] = max(abs(v[i].front()), v[i].back())*2;
    dp[n] = len[n];
    for (int i=n-1; i>=1; i--) {
        dp[i] = len[i] + dp[i+1];
        for (int j=i+1; j<=n; j++) {
            dp[i] = min(dp[i], max(len[i], max(x[j]-x[i], len[j])) + ((j<n) ? dp[j+1] : 0));
        }
    }
    printf("%d\n", dp[1]);
    return 0;
}