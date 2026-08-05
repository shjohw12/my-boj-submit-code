#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;

int n;
int A[1002];
int dp[1002][1002][202];

int f(int le, int ri, int t, int sum) {
    if (le == 0) le = n;
    if (ri == n+1) ri = 1;
    if (le == ri) return A[le];
    if (dp[le][ri][t] >= 0) return dp[le][ri][t];

    int ret;
    int nt = A[le]*2;
    if (nt >= t) {
        ret = sum - f(le-1, ri, nt-t, sum-A[le]);
    }
    else {
        ret = f(le-1, ri, t-nt, sum-A[le]) + A[le];
    }
    nt = A[ri]*2;
    if (nt >= t) {
        ret = max(ret, sum - f(le, ri+1, nt-t, sum-A[ri]));
    }
    else {
        ret = max(ret, f(le, ri+1, t-nt, sum-A[ri]) + A[ri]);
    }
    return dp[le][ri][t] = ret;
}

int main() {
    scanf("%d", &n);
    int sum = 0;
    for (int i=1; i<=n; i++) {
        int a;
        scanf("%d", &a);
        sum += (A[i]=a);
    }
    if (n == 1) {
        printf("%d\n", A[1]);
        return 0;
    }
    memset(dp, -1, sizeof(dp));
    int brz = f(0, 2, A[1]*2-1, sum-A[1]);
    for (int i=2; i<=n; i++) {
        brz = min(brz, f(i-1, i+1, A[i]*2-1, sum-A[i]));
    }
    printf("%d\n", sum-brz);
    return 0;
}