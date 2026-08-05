#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;
const int R = 1e9+9;

ll dp[N];
int main() {
    ll n, k;
    scanf("%lld%lld", &n,&k);
    dp[0] = 1;
    dp[1] = k;
    dp[2] = dp[1]*k;
    dp[3] = dp[2]*k;
    dp[4] = dp[3]*k;
    for (int i=5; i<=n; i++) {
        dp[i] = ((dp[i-1]*k) % R - (((dp[i-5]*2) % R + ((i-7 < 0) ? 0 : dp[i-7]*(k-1)) % R)) % R) % R;
        if (dp[i] < 0) dp[i] += R;
    }
    printf("%lld\n", dp[n]);
    return 0;
}