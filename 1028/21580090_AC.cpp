#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

int A[755][755], dp[755][755][2];
int main() {
    int n,m; scanf("%d%d", &n,&m);
    for (int i=1; i<=n; i++) {
        getchar();
        for (int j=1; j<=m; j++) A[i][j] = (getchar() == '1') ? 1 : 0;
    }
    int res = 0;
    for (int j=1; j<=m; j++) {
        for (int i=1; i<=n; i++) {
            if (!A[i][j]) continue;
            dp[i][j][0] = dp[i-1][j-1][0] + 1;
            dp[i][j][1] = dp[i+1][j-1][1] + 1;
            int prev = min(dp[i-1][j-1][0], dp[i+1][j-1][1]);
            for (int k=0; k<=prev; k++) {
                if (min(dp[i-k][j-k][1], dp[i+k][j-k][0]) > k) res = max(res, k+1);
            }
        }
    }
    printf("%d\n", res);
    return 0;
}