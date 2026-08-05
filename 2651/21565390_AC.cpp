#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 105;
const ll inf = 1e18;

int A[N], B[N], par[N];
ll dp[N];
int main() {
    int k,n;
    scanf("%d%d", &k,&n);
    for (int i=0; i<=n; i++) scanf("%d", A+i);
    for (int i=1; i<=n; i++) scanf("%d", B+i);
    dp[n] = B[n];
    par[n] = n+1;
    for (int i=n-1; i>=0; i--) {
        int sum = 0;
        dp[i] = inf;
        for (int j=i; j<=n; j++) {
            sum += A[j];
            if (sum > k) break;
            if (dp[i] > dp[j+1]) {
                dp[i] = dp[j+1];
                par[i] = j+1;
            }
        }
        dp[i] += B[i];
    }
    printf("%lld\n", dp[0]);
    vector <int> res;
    int cur = par[0];
    while (cur <= n) {
        res.pb(cur);
        cur = par[cur];
    }
    printf("%d\n", res.size());
    for (int a : res) printf("%d ", a);
    return 0;
}