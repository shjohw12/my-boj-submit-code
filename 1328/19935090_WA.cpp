#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 105;
const int R = 1e9+7;

int n;
ll dp[nsize][nsize][nsize];
ll fdp[nsize];

ll fac(int a) {
    if (fdp[a]) return fdp[a];
    return fdp[a] = (a*fac(a-1)) % R;
}

ll f(int lw, int rw, int cur, int reml, int remr) {
    if (lw <= reml) return 0;
    if (n+1 - rw <= remr) return 0;
    if (dp[lw-reml][n+1-rw-remr][cur] >= 0)
        return dp[lw-reml][n+1-rw-remr][cur];
    if (reml == 0 && remr == 0) {
        if (lw == 1 && rw == n)
            return dp[lw-reml][n+1-rw-remr][cur] = fac(cur);
        return dp[lw-reml][n+1-rw-remr][cur] = 0;
    }
    if (cur == 0) return dp[lw-reml][n+1-rw-remr][cur] = 0;
    ll ret = 0;
    if (reml > 0) {
        for (int i = 1; i < lw; i++) {
            ret = (ret + f(i, rw, cur-1, reml-1, remr)) % R;
        }
    }
    if (remr > 0) {
        for (int i = rw+1; i <= n; i++) {
            ret = (ret + f(lw, i, cur-1, reml, remr-1)) % R;
        }
    }
    for (int i = lw+1; i < rw; i++) {
        ret = (ret + f(lw, rw, cur-1, reml, remr)) % R;
    }
    return dp[lw-reml][n+1-rw-remr][cur] = ret;
}

int main() {
    int l, r;
    scanf("%d%d%d", &n,&l,&r);
    memset(dp, -1, sizeof(dp));
    fdp[0] = 1;
    ll res = 0;
    for (int i = 1; i <= n; i++) {
        res = (res + f(i, i, n-1, l-1, r-1)) % R;
    }
    printf("%lld", res);
    return 0;
}