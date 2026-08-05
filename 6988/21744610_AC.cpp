#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 3e3+5;

int A[N];
pll dp[N][N];
int main() {
    int n; scanf("%d", &n);
    for (int i=1; i<=n; i++) scanf("%d", A+i);
    dp[n-1][n] = {A[n-1]+A[n], 2};
    ll res = 0;
    for (int i=n-2; i>=1; i--) {
        for (int j=i+1; j<=n; j++) {
            int dif = A[j]-A[i];
            int idx = lower_bound(A+j+1, A+n+1, A[j]+dif) - A;
            if (idx <= n && A[idx] == A[j]+dif) {
                dp[i][j] = {dp[j][idx].fi + A[i], dp[j][idx].se+1};
            }
            else {
                dp[i][j] = {A[i]+A[j], 2};
            }
            if (dp[i][j].se >= 3) res = max(res, dp[i][j].fi);
        }
    }
    printf("%lld\n", res);
    return 0;
}