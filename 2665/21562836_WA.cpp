#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;
const int inf = 1e9;

int dp[55][55];
bool A[55][55];

int main() {
    int n;
    scanf("%d", &n);
    for (int i=1; i<=n; i++) {
        getchar();
        for (int j=1; j<=n; j++) {
            if (getchar() == '0') A[i][j] = 1;
        }
    }
    for (int i=0; i<=n; i++) {
        for (int j=0; j<=n; j++) dp[i][j] = inf;
    }
    dp[1][1] = 0;
    for (int i=3; i<=2*n; i++) {
        for (int k=1; k<=i-1; k++) {
            if (k > n || i-k > n) continue;
            dp[k][i-k] = min(dp[k-1][i-k], dp[k][i-k-1]) + (A[k][i-k] ? 1 : 0);
        }
    }
    printf("%d\n", dp[n][n]);
    return 0;
}