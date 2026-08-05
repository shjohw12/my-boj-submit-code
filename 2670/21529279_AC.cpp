#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e4+5;

double A[N], dp[N];
int main() {
    int n; scanf("%d", &n);
    for (int i=1; i<=n; i++) scanf("%lf", A+i);
    double res;
    res = dp[1] = A[1];
    for (int i=2; i<=n; i++) {
        dp[i] = max(dp[i-1]*A[i], A[i]);
        res = max(res, dp[i]);
    }
    printf("%.3lf\n", res);
    return 0;
}