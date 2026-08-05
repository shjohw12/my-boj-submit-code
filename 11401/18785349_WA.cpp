#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define R (1000000007)
ll dp[32];
ll remDp[2000001];
ll resDp[2000001];

ll powRem(ll n) {
    if (remDp[n]) return remDp[n];
    ll res;
    dp[0] = n;
    ll k = R - 2;
    if (k & 1) res = n;
    else res = 1;
    k >>= 1;
    for (int i = 1; k > 0; k >>= 1, i++) {
        dp[i] = (dp[i - 1] * dp[i - 1]) % R;
        if (k & 1) res = (res * dp[i]) % R;
    }
    return remDp[n] = res;
}

int main() {
    ll n, k;
    scanf("%lld %lld", &n, &k);
    if (k == 0) {
        printf("1");
        exit(0);
    }
    if ((n / 2) < k) k = n - k;
    for (int i = 2; i <= k; i++) {
        ll res = powRem(i);
        for (int j = 2; i * j <= k; j++) {
            if (remDp[i * j] == 0) remDp[i * j] = (res * powRem(j)) % R;
        }
    }
    resDp[1] = n;
    for (int i = 2; i <= k; i++) {
        resDp[i] = (((resDp[i - 1] * (n - i + 1)) % R) * (remDp[i])) % R;
    }
    printf("%lld", resDp[k]);
    return 0;
}