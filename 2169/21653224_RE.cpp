#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5, inf = 1e9;

int A[1005][1005], dp[1005][1005][2];
int main() {
    int n,m; scanf("%d%d", &n,&m);
    assert(n<1000 || m<1000);
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            scanf("%d", &A[i][j]);
            dp[i][j][0] = dp[i][j][1] = -inf;
        }
    }
    for (int i=m; i>=1; i--) {
        dp[n][i][1] = dp[n][i+1][1] + A[n][i];
    }
    for (int i=n-1; i>=1; i--) {
        dp[i][1][0] = A[i][1] + max(dp[i+1][1][0], dp[i+1][1][1]);
        for (int j=2; j<=m; j++) {
            dp[i][j][0] = A[i][j] + max(dp[i][j-1][0], max(dp[i+1][j][0], dp[i+1][j][1]));
        }
        dp[i][m][1] = A[i][m] + max(dp[i+1][m][0], dp[i+1][m][1]);
        for (int j=m-1; j>=1; j--) {
            dp[i][j][1] = A[i][j] + max(dp[i][j+1][1], max(dp[i+1][j][0], dp[i+1][j][1]));
        }
    }
    printf("%d\n", max(dp[1][1][0], dp[1][1][1]));
    return 0;
}