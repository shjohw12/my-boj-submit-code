#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;

int A[1005][1005], sum[1005][1005], dp[1005][1005];
int main() {
    int n,m; scanf("%d%d", &n,&m);
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) scanf("%d", &A[i][j]);
    }
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            sum[i][j] = sum[i][j-1] + A[i][j];
        }
    }
    for (int i=1; i<=m; i++) {
        dp[n][i] = sum[n][m] - sum[n][i-1];
    }
    for (int i=n-1; i>=1; i--) {
        for (int j=1; j<=m; j++) {
            dp[i][j] = sum[i][j] + dp[i+1][1];
            for (int k=2; k<=m; k++) {
                if (j >= k) dp[i][j] = max(dp[i][j], sum[i][j] - sum[i][k-1] + dp[i+1][k]);
                else dp[i][j] = max(dp[i][j], sum[i][k] - sum[i][j-1] + dp[i+1][k]);
            }
        }
    }
    printf("%d\n", dp[1][1]);
    return 0;
}