#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e6+5;

int fib[45], fibsum[45], dp[45];
int main() {
    fibsum[1] = fib[0] = fib[1] = 1;
    int n,k; scanf("%d%d", &n,&k);
    for (int i=2; i<=n; i++) fib[i] = fib[i-1] + fib[i-2];
    for (int i=2; i<=n; i++) fibsum[i] = fibsum[i-1] + fib[i];
    dp[1] = 1, dp[2] = 2;
    for (int i=3; i<=n; i++) {
        dp[i] = dp[i-1] + dp[i-2] + fibsum[i-1];
    }
    printf("%d\n", dp[n-k+1]*fib[k-1] + dp[k]*fib[n-k] - fib[k-1]*fib[n-k]);
    return 0;
}