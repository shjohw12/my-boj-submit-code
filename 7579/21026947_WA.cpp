#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 105;
const int inf = 1e4+5;

int A[N], B[N], dp[N][inf];
int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    for (int i=1; i<=n; i++) scanf("%d", A+i);
    for (int i=1; i<=n; i++) scanf("%d", B+i);
    dp[1][B[1]] = A[1];
    int res = inf;
    for (int i=2; i<=n; i++) {
        int a = A[i], b = B[i];
        for (int j=0; j<B[i]; j++) {
            dp[i][j] = dp[i-1][j];
            if (dp[i][j] >= m) res = min(res, j);
        }
        for (int j=0; j+B[i] < inf; j++) {
            dp[i][j+B[i]] = max(dp[i-1][j+B[i]], dp[i-1][j] + A[i]);
            if (dp[i][j+B[i]] >= m) res = min(res, j+B[i]);
        }
    }
    printf("%d\n", res);
    return 0;
}