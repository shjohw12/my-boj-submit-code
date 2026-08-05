#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const ll inf = 1e18;

int val[2005];
ll dp[2005][2005];
vector <int> idx;
int main() {
    int n; scanf("%d", &n);
    for (int i=0; i<n; i++) {
        scanf("%d", val+i);
        idx.pb(val[i]);
    }
    sort(idx.begin(), idx.end());
    idx.erase(unique(idx.begin(), idx.end()), idx.end());
    int m = idx.size();
    for (int j=0; j<m; j++) {
        dp[0][j] = abs(val[0]-idx[j]);
    }
    for (int i=1; i<n; i++) {
        for (int j=0; j<m; j++) dp[i][j] = inf;
    }
    for (int i=1; i<n; i++) {
        dp[i][0] = dp[i-1][0] + abs(val[i]-idx[0]);
        for (int j=1; j<m; j++) {
            dp[i][j] = min(dp[i][j-1] + abs(val[i]-idx[j]) - abs(val[i]-idx[j-1]), dp[i-1][j] + abs(val[i]-idx[j]));
        }
    }
    ll res = dp[n-1][0];
    for (int j=1; j<m; j++) res = min(res, dp[n-1][j]);
    reverse(val, val+n);
    for (int j=0; j<m; j++) {
        dp[0][j] = abs(val[0]-idx[j]);
    }
    for (int i=1; i<n; i++) {
        for (int j=0; j<m; j++) dp[i][j] = inf;
    }
    for (int i=1; i<n; i++) {
        dp[i][0] = dp[i-1][0] + abs(val[i]-idx[0]);
        for (int j=1; j<m; j++) {
            dp[i][j] = min(dp[i][j-1] + abs(val[i]-idx[j]) - abs(val[i]-idx[j-1]), dp[i-1][j] + abs(val[i]-idx[j]));
        }
    }
    for (int j=0; j<m; j++) res = min(res, dp[n-1][j]);
    printf("%lld\n", res);
    return 0;
}