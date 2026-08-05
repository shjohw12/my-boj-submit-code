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

int n, al, ar;
int dp[nsize][nsize][nsize];
int fdp[nsize];

int fac(int a) {
    if (fdp[a]) return fdp[a];
    return fdp[a] = (a*fac(a-1)) % R;
}

int f(int lw, int rw, int cur, int l, int r) {
    if (dp[lw][rw][cur] >= 0) return dp[lw][rw][cur];
    if (lw <= al - l) return dp[lw][rw][cur] = 0;
    if (n+1 - rw <= ar - r) return dp[lw][rw][cur] = 0;
    if (l == al && r == ar) {
        if (lw == 1 && rw == n) return dp[lw][rw][cur] = fac(cur);
        return dp[lw][rw][cur] = 0;
    }
    if (cur == 0) return dp[lw][rw][cur] = 0;
    int ret = 0;
    if (al - l > 0) {
        for (int i = 1; i < lw; i++) {
            ret = (ret + f(i, rw, cur-1, l+1, r)) % R;
        }
    }
    if (ar - r > 0) {
        for (int i = rw+1; i <= n; i++) {
            ret = (ret + f(lw, i, cur-1, l, r+1)) % R;
        }
    }
    for (int i = lw+1; i < rw; i++) {
        ret = (ret + f(lw, rw, cur-1, l, r)) % R;
    }
    return dp[lw][rw][cur] = ret;
}

int main() {
    scanf("%d%d%d", &n,&al,&ar);
    memset(dp, -1, sizeof(dp));
    fdp[0] = 1;
    int res = 0;
    for (int i = 1; i <= n; i++) {
        res = (res + f(i, i, n-1, 1, 1)) % R;
    }
    printf("%d", res);
    return 0;
}