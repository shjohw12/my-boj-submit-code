#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const ll inf = 1e18;

ll A[2005], dp[2005][2005][2];
int main() {
    int n; scanf("%d", &n);
    for (int i=1; i<=n; i++) scanf("%lld", A+i);
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) dp[i][j][0] = dp[i][j][1] = inf;
    }
    dp[1][1][0] = dp[1][1][1] = 0;
    for (int i=2; i<=n; i++) {
        ll tmp = 0;
        for (int j=i-1; j>=1; j--) {
            tmp += abs(A[j]-A[i]);
        }
        dp[i][i][0] = dp[i][i][1] = tmp;
        for (int j=i-1; j>=1; j--) {
            if (A[j] <= A[i]) {
                dp[i][i][0] = min(dp[i][i][0], dp[i-1][j][0]);
            }
            if (A[j] >= A[i]) {
                dp[i][i][1] = min(dp[i][i][1], dp[i-1][j][1]);
            }
            dp[i][j][0] = dp[i-1][j][0] + abs(A[j]-A[i]);
            dp[i][j][1] = dp[i-1][j][1] + abs(A[j]-A[i]);
        }
    }
    ll res = min(dp[n][1][0], dp[n][1][1]);
    for (int i=2; i<=n; i++) res = min(res, min(dp[n][i][0], dp[n][i][1]));
    printf("%lld\n", res);
    return 0;
}