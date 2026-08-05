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

ll dp[nsize][nsize][nsize];

ll f(int n, int l, int r) {
    if (n < l || n < r) return 0;
    if (n == 0) {
        if (l == 0 && r == 0) return 1;
        return 0;
    }
    if (dp[n][l][r] >= 0) return dp[n][l][r];
    ll res = 0;
    if (n == 1) {
        res = f(n-1, l-1, r-1) % R;
    }
    else {
        res = (f(n-1, l-1, r) % R + f(n-1, l, r-1) % R) % R;
        if (n > 2) {
            res = (res + ((n-2)*(f(n-1, l, r) % R)) % R) % R;
        }
    }
    return dp[n][l][r] = res;
}

int main() {
    int n, l, r;
    scanf("%d%d%d", &n,&l,&r);
    memset(dp, -1, sizeof(dp));
    printf("%lld", f(n, l, r));
    return 0;
}