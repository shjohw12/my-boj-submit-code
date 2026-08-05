#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 5e4+5;

int n, k, A[N], sum[N], dp[N][3];

int f(int idx, int left) {
    if (!left) return 0;
    if (idx+k > n) return sum[n] - sum[idx-1];
    if (dp[idx][left] >= 0) return dp[idx][left];
    return dp[idx][left] = max(f(idx+1, left), f(idx+k, left-1) + sum[idx+k-1] - sum[idx-1]);
}

int main() {
    scanf("%d", &n);
    for (int i=1; i<=n; i++) scanf("%d", A+i);
    scanf("%d", &k);
    for (int i=1; i<=n; i++) sum[i] = sum[i-1] + A[i];
    memset(dp, -1, sizeof(dp));
    printf("%d\n", f(1, 3));
    return 0;
}