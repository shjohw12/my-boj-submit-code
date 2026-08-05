#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 505;

int n, m, res = 0;
int A[N][N];
ll dp[N][N];

ll f(int r, int c, ll val) {
    if (r == n && c == m) return val;
    if (dp[r][c] >= 0) return dp[r][c] * val;
    ll ret = 0;
    if (A[r+1][c] > 0 && A[r+1][c] < A[r][c]) ret += f(r+1, c, val);
    if (A[r-1][c] > 0 && A[r-1][c] < A[r][c]) ret += f(r-1, c, val);
    if (A[r][c-1] > 0 && A[r][c-1] < A[r][c]) ret += f(r, c-1, val);
    if (A[r][c+1] > 0 && A[r][c+1] < A[r][c]) ret += f(r, c+1, val);
    return (dp[r][c] = ret / val) * val;
}

int main() {
    scanf("%d%d", &n,&m);
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) scanf("%d", &A[i][j]);
    }
    memset(dp, -1, sizeof(dp));
    printf("%lld\n", f(1, 1, 1));
    return 0;
}