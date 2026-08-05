#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2005;

ll pw2[10], w[N][10], e[N][10], dp[N];

ll solve(int le, int ri) {
    ll wmax = 0, emax = 0;
    while (le <= ri) {
        int i=9;
        for (; i>=0; i--) {
            if (le+pw2[i]-1 <= ri) break;
        }
        wmax = max(wmax, w[le][i]);
        emax = max(emax, e[le][i]);
        le += pw2[i];
    }
    return wmax*emax;
}


int main() {
    int n;
    scanf("%d", &n);
    pw2[0] = 1;
    for (int i=1; i<10; i++) pw2[i] = pw2[i-1]*2;
    for (int i=1; i<=n; i++) scanf("%lld", &w[i][0]);
    for (int i=1; i<=n; i++) scanf("%lld", &e[i][0]);
    for (int i=1; i<10; i++) {
        for (int j=1; j<=n; j++) {
            w[j][i] = max(w[j][i-1], w[j+pw2[i-1]][i-1]);
            e[j][i] = max(e[j][i-1], e[j+pw2[i-1]][i-1]);
        }
    }
    dp[n] = w[n][0]*e[n][0];
    for (int i=n-1; i>=1; i--) {
        dp[i] = w[i][0]*e[i][0] + dp[i+1];
        for (int j=i+1; j<=n; j++) {
            dp[i] = min(dp[i], solve(i, j) + dp[j+1]);
        }
    }
    printf("%lld\n", dp[1]);
    return 0;
}